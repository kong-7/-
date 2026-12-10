#define _CRT_SECURE_NO_WARNINGS                            // 关闭 MSVC 的 C4996 警告

#include "UserManager.h"                                   // 包含本类声明
#include <fstream>                                         // 文件流：读写 users.txt
#include <sstream>                                         // 字符串流：按行解析用户档案
#include <iostream>                                        // 标准输出：打印排行榜与成绩
#include <iomanip>                                         // 格式控制：fixed、setprecision
using namespace std;                                       // 引入标准命名空间

UserManager::UserManager(const char *file)                 // 构造：记录文件名并自动读档
{                                                             // 函数体开始
    fileName = file;                                       // 保存用户档案文件名
    loggedIn = false;                                      // 初始为未登录：门禁默认关闭
    loadUsers();                                           // 从文件恢复已有用户
}                                                          // 结束：程序启动后用户必须先注册或登录

int UserManager::findUser(const string &name) const        // 按用户名查找下标
{                                                             // 函数体开始
    for (unsigned int i = 0; i < users.size(); i++)        // 线性遍历用户数组
    {                                                         // 分支/循环体开始
        if (users[i].name == name)                         // 找到同名用户
            return (int)i;                                 // 返回其下标
    }                                                         // 分支/循环体结束
    return -1;                                             // 没找到返回 -1，供注册与登录判断
}                                                          // 结束

bool UserManager::loadUsers()                               // 从文件读入全部用户档案
{                                                             // 函数体开始
    ifstream in(fileName.c_str());                          // 打开文件（c_str() 兼容老标准的文件流构造）
    if (!in)                                                // 文件不存在（首次运行）
        return false;                                       // 返回失败，users 保持为空

    users.clear();                                          // 清空现有数组，避免重复加载
    string line;                                            // 保存文件中的一行
    while (getline(in, line))                               // 逐行读取整个文件
    {                                                         // 分支/循环体开始
        if (line.empty())                                   // 跳过空行
            continue;                                       // 继续下一行

        istringstream row(line);                            // 把这一行包成字符串流，按列解析
        string name, password;                              // 前两列：用户名、密码
        int score = 0, questions = 0, seconds = 0;          // 后三列默认值，兼容旧文件

        if (!(row >> name >> password >> score))            // 至少要有用户名、密码、得分三列
            continue;                                       // 格式不对就跳过该行
        if (!(row >> questions))                            // 尝试读第 4 列（做题数）
            questions = 0;                                  // 旧版 3 列文件没有，补 0
        if (!(row >> seconds))                              // 尝试读第 5 列（用时）
            seconds = 0;                                    // 旧版文件没有，补 0

        users.push_back(User(name, password, score, questions, seconds));  // 调带参构造，加入数组
    }                                                         // 分支/循环体结束

    in.close();                                             // 关闭文件流
    return true;                                            // 读档成功
}                                                          // 结束：按行解析避免把下一行用户名误读成数字

bool UserManager::saveUsers() const                         // 把全部用户写回文件
{                                                             // 函数体开始
    ofstream out(fileName.c_str());                         // 以覆盖方式打开
    if (!out)                                               // 打开失败
        return false;                                       // 返回失败

    for (unsigned int i = 0; i < users.size(); i++)         // 遍历所有用户
    {                                                         // 分支/循环体开始
        out << users[i].name << " "                         // 第 1 列：用户名
            << users[i].password << " "                     // 第 2 列：密码
            << users[i].totalScore << " "                   // 第 3 列：累计得分
            << users[i].totalQuestions << " "               // 第 4 列：累计做题数
            << users[i].totalSeconds << endl;               // 第 5 列：累计用时并换行
    }                                                         // 分支/循环体结束
    out.close();                                            // 关闭文件流
    return true;                                            // 写档成功
}                                                          // 结束：注册与每次练习后都会调用

double UserManager::accuracyOf(const User &u) const         // 计算正确率（百分比）
{                                                             // 分支/循环体开始
    if (u.totalQuestions <= 0)                              // 未做过题，避免除以 0
        return 0.0;                                         // 正确率记 0
    return u.totalScore * 100.0 / (u.totalQuestions * 10.0);  // 得分 ÷（题数 × 每题满分 10）× 100
}                                                          // 结束：与题库每题满分 10 分的口径一致

double UserManager::avgSecondsOf(const User &u) const       // 计算平均每题用时（秒）
{                                                             // 分支/循环体开始
    if (u.totalQuestions <= 0)                              // 未练习过
        return 1.0e9;                                       // 返回极大值，让该用户排在速度榜最后
    return (double)u.totalSeconds / u.totalQuestions;       // 总用时 ÷ 题数
}                                                          // 结束：升序排序时极大值自然沉底

void UserManager::sortByAccuracy(vector<User> &rank) const  // 按正确率降序排序（冒泡）
{                                                             // 函数体开始
    for (unsigned int i = 0; i + 1 < rank.size(); i++)      // 外层控制轮数
    {                                                         // 分支/循环体开始
        for (unsigned int j = 0; j + 1 < rank.size() - i; j++)  // 内层相邻比较
        {                                                     // 分支/循环体开始
            if (accuracyOf(rank[j]) < accuracyOf(rank[j + 1]))   // 前者正确率更低
            {                                                 // 分支/循环体开始
                User temp = rank[j];                       // 暂存前者
                rank[j] = rank[j + 1];                     // 前者换成后者
                rank[j + 1] = temp;                        // 后者换成暂存值
            }                                                 // 分支/循环体结束
        }                                                     // 分支/循环体结束
    }                                                         // 分支/循环体结束
}                                                          // 结束：大学课程范围内的冒泡排序，不引入 STL 算法

void UserManager::sortBySpeed(vector<User> &rank) const     // 按平均用时升序排序（冒泡）
{                                                             // 函数体开始
    for (unsigned int i = 0; i + 1 < rank.size(); i++)      // 外层控制轮数
    {                                                         // 分支/循环体开始
        for (unsigned int j = 0; j + 1 < rank.size() - i; j++)  // 内层相邻比较
        {                                                     // 分支/循环体开始
            if (avgSecondsOf(rank[j]) > avgSecondsOf(rank[j + 1]))   // 前者更慢
            {                                                 // 分支/循环体开始
                User temp = rank[j];                       // 暂存前者
                rank[j] = rank[j + 1];                     // 前者换成后者
                rank[j + 1] = temp;                        // 后者换成暂存值
            }                                                 // 分支/循环体结束
        }                                                     // 分支/循环体结束
    }                                                         // 分支/循环体结束
}                                                          // 结束：两个排序函数结构相同，只是比较依据不同

bool UserManager::registerUser(const string &name, const string &password)  // 注册新用户
{                                                             // 函数体开始
    if (name.empty() || password.empty())                   // 用户名或密码为空
        return false;                                       // 拒绝注册
    if (findUser(name) >= 0)                               // 用户名已存在
        return false;                                       // 拒绝重名

    users.push_back(User(name, password, 0, 0, 0));         // 新增用户，三项统计清零
    return saveUsers();                                     // 立即写回文件，返回是否成功
}                                                          // 结束：注册成功后仍需单独登录，注册与登录职责分离

bool UserManager::login(const string &name, const string &password)         // 登录：门禁的开关
{                                                             // 函数体开始
    int idx = findUser(name);                               // 先找用户
    if (idx < 0)                                            // 用户不存在
        return false;                                       // 登录失败
    if (users[idx].password != password)                    // 密码不匹配
        return false;                                       // 登录失败

    current = users[idx];                                   // 保存当前登录用户的档案副本
    loggedIn = true;                                        // ★置真：主程序的门禁由此放行
    return true;                                            // 登录成功
}                                                          // 结束

void UserManager::logout()                                  // 注销：关闭门禁
{                                                             // 函数体开始
    loggedIn = false;                                       // ★置假：主菜单循环条件不再成立，自动退回登录页
}                                                          // 结束：不清空 users 数组，账号数据仍保留

bool UserManager::isLoggedIn() const                        // 查询登录状态
{                                                             // 函数体开始
    return loggedIn;                                        // 主程序用它作为唯一的通行证判断
}                                                          // 结束

string UserManager::currentName() const                     // 返回当前用户名
{                                                             // 函数体开始
    return loggedIn ? current.name : string("游客");        // 未登录时返回「游客」，避免读到无效数据
}                                                          // 结束

void UserManager::addPractice(int questions, int score, int seconds)  // 累加一次练习的统计
{                                                             // 函数体开始
    if (!loggedIn || questions <= 0)                        // 未登录或题数无效则不计入
        return;                                             // 直接返回

    int idx = findUser(current.name);                       // 找到当前用户在数组中的位置
    if (idx < 0)                                            // 用户已被删除等异常情况
        return;                                             // 直接返回

    users[idx].totalScore     += score;                     // 累加本轮得分
    users[idx].totalQuestions += questions;                 // 累加本轮题数
    users[idx].totalSeconds   += seconds;                   // 累加本轮用时
    current = users[idx];                                   // 同步更新当前会话的档案副本
    saveUsers();                                            // 写回文件持久化
}                                                          // 结束：只有登录后答题才会被计入个人档案

void UserManager::showRanking() const                       // 打印两个排行榜
{                                                             // 函数体开始
    if (users.empty())                                      // 还没有任何用户
    {                                                         // 分支/循环体开始
        cout << "  目前还没有任何用户。" << endl;             // 友好提示
        return;                                             // 提前返回
    }                                                         // 分支/循环体结束

    cout << fixed << setprecision(2);                       // 两位小数

    vector<User> byAccuracy(users);                         // 拷贝一份用户数组用于正确率排序
    sortByAccuracy(byAccuracy);                             // 降序排列
    cout << "========== 排行榜一：按正确率 ==========" << endl;  // 榜一标题
    cout << "名次    用户名        正确率       得分/题数" << endl;  // 表头
    for (unsigned int i = 0; i < byAccuracy.size(); i++)    // 逐行输出
    {                                                         // 分支/循环体开始
        cout << (i + 1) << "       " << byAccuracy[i].name  // 名次与用户名
             << "        " << accuracyOf(byAccuracy[i]) << "%      "  // 续行：正确率
             << byAccuracy[i].totalScore << "/"             // 续行：累计得分
             << byAccuracy[i].totalQuestions << "题" << endl;  // 续行：累计题数
    }                                                         // 分支/循环体结束

    vector<User> bySpeed(users);                            // 再拷贝一份用于速度排序
    sortBySpeed(bySpeed);                                   // 升序排列（快的在前）
    cout << "========== 排行榜二：按答题速度 ==========" << endl;  // 榜二标题
    cout << "名次    用户名        平均每题用时" << endl;     // 表头
    for (unsigned int i = 0; i < bySpeed.size(); i++)       // 逐行输出
    {                                                         // 分支/循环体开始
        cout << (i + 1) << "       " << bySpeed[i].name << "        ";  // 名次与用户名
        if (bySpeed[i].totalQuestions <= 0)                 // 尚未练习过
            cout << "尚未练习" << endl;                      // 不显示无穷大的平均用时
        else                                                // 有练习记录
            cout << avgSecondsOf(bySpeed[i]) << " 秒" << endl;  // 显示平均每题用时
    }                                                         // 分支/循环体结束
    cout << "=========================================" << endl;  // 结束分隔线
}                                                          // 结束：两个维度排出不同名次，正是扩展要求的重点

void UserManager::showMyStats() const                       // 显示当前用户的成绩与两项排名
{                                                             // 函数体开始
    if (!loggedIn)                                          // 未登录（主程序已保证不会发生，仍作防御）
    {                                                         // 分支/循环体开始
        cout << "  请先登录，再查看自己的成绩。" << endl;      // 友好提示
        return;                                             // 提前返回
    }                                                         // 分支/循环体结束

    int idx = findUser(current.name);                       // 找当前用户下标
    if (idx < 0)                                            // 异常情况
    {                                                         // 分支/循环体开始
        cout << "  没有找到当前用户的信息。" << endl;         // 友好提示
        return;                                             // 提前返回
    }                                                         // 分支/循环体结束

    const User &u = users[idx];                             // 常量引用：只读访问，不产生拷贝
    cout << fixed << setprecision(2);                       // 两位小数
    cout << "============ 我的成绩 ============" << endl;    // 标题
    cout << "用户名：" << u.name << endl;                    // 用户名
    cout << "累计做题：" << u.totalQuestions << " 题" << endl;  // 累计题数
    cout << "累计得分：" << u.totalScore << " 分";           // 累计得分（后面按情况补满分说明）
    if (u.totalQuestions > 0)                               // 有做题数，可算满分
        cout << "（满分 " << u.totalQuestions * 10 << " 分）";  // 显示满分
    else                                                    // 旧版 3 列文件没有做题数
        cout << "（旧版记录未保存做题数）";                   // 避免出现「满分 0 分」的怪显示
    cout << endl;                                           // 换行
    cout << "正确率：" << accuracyOf(u) << "%" << endl;      // 正确率
    cout << "累计用时：" << u.totalSeconds << " 秒，平均每题 "  // 累计用时
         << (u.totalQuestions > 0 ? avgSecondsOf(u) : 0.0) << " 秒" << endl;  // 续行：平均用时

    vector<User> byAccuracy(users);                         // 拷贝数组算正确率名次
    sortByAccuracy(byAccuracy);                             // 降序排列
    vector<User> bySpeed(users);                            // 拷贝数组算速度名次
    sortBySpeed(bySpeed);                                   // 升序排列

    int accRank = 1;                                        // 正确率名次，默认第 1
    int spdRank = 1;                                        // 速度名次，默认第 1
    for (unsigned int i = 0; i < byAccuracy.size(); i++)    // 在正确率榜中找自己
    {                                                         // 分支/循环体开始
        if (byAccuracy[i].name == u.name)                   // 找到同名用户
        {                                                     // 分支/循环体开始
            accRank = (int)i + 1;                           // 记录名次
            break;                                          // 提前结束
        }                                                     // 分支/循环体结束
    }                                                         // 分支/循环体结束
    for (unsigned int i = 0; i < bySpeed.size(); i++)       // 在速度榜中找自己
    {                                                         // 分支/循环体开始
        if (bySpeed[i].name == u.name)                      // 找到同名用户
        {                                                     // 分支/循环体开始
            spdRank = (int)i + 1;                           // 记录名次
            break;                                          // 提前结束
        }                                                     // 分支/循环体结束
    }                                                         // 分支/循环体结束

    cout << "正确率排名：第 " << accRank << " 名（共 "       // 打印正确率名次
         << users.size() << " 人）" << endl;                 // 续行：总人数
    cout << "速度排名：  第 " << spdRank << " 名（共 "       // 打印速度名次
         << users.size() << " 人）" << endl;                 // 续行：总人数
    cout << "===================================" << endl;   // 结束分隔线
}                                                          // 结束：整个用户管理模块到此结束
