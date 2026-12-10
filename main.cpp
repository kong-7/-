#define _CRT_SECURE_NO_WARNINGS                              // 关闭 MSVC 的 C4996 警告，避免 SDL 检查把 C 风格函数提升为编译错误

#include <iostream>                                          // 标准输入输出流：cin、cout、endl
#include <iomanip>                                           // 输出格式控制：fixed、setprecision
#include <cstdlib>                                           // rand()、srand() 所在头文件
#include <ctime>                                             // time(0)：播随机种子与记录答题用时
#include <string>                                            // string 类：保存用户名、密码
#include <fstream>                                           // 文件流：读取错题本内容
#include "QuestionBank.h"                                    // 题库类：组合工厂，管理题目、作答与成绩
#include "UserManager.h"                                     // 用户管理类：注册、登录、注销、排行榜
using namespace std;                                         // 引入标准命名空间，课程代码常用写法

const char *QUESTIONS_FILE = "questions.txt";                // 题目记录文件名，供保存与恢复使用
const char *WRONG_FILE     = "wrong.txt";                    // 错题本文件名，做错时追加写入
const char *USERS_FILE     = "users.txt";                    // 用户档案文件名，保存账号与累计统计

void showLoginMenu()                                         // 登录前页面：只提供注册、登录、退出三项
{                                                             // 函数体开始
    cout << endl;                                            // 空一行，让菜单与上次输出分开
    cout << "============ 用户管理 ============" << endl;       // 页面标题，明确这是用户管理阶段
    cout << "当前状态：未登录" << endl;                         // 显式提示当前未通过门禁
    cout << "   1. 注册新用户" << endl;                        // 注册入口
    cout << "   2. 登录" << endl;                              // 登录入口
    cout << "   0. 退出系统" << endl;                          // 未登录状态下唯一的退出方式
    cout << "---------------------------------" << endl;     // 分隔线
    cout << "提示：注册或登录成功后，才能进入练习系统。" << endl;  // 门禁规则说明，告诉用户为什么看不到答题菜单
    cout << "      登录后的主菜单提供「注销」功能。" << endl;     // 说明注销按钮的位置，避免用户在此页找不到
    cout << "=================================" << endl;     // 分隔线
    cout << "请输入你的选择（0-2）：";                         // 输入提示，范围随菜单收窄为 0-2
}                                                             // 函数体结束

void showMainMenu(const string &user)                        // 登录后主菜单：只有已登录用户才会看到
{                                                             // 函数体开始
    cout << endl;                                            // 空一行，界面更清晰
    cout << "========几何图形题库系统========" << endl;       // 主页面标题
    cout << "当前用户：" << user << endl;                      // 显示当前登录者，体现会话状态
    cout << "   1. 开始练习" << endl;                         // 答题入口，门禁放行后的核心功能
    cout << "   2. 成绩汇总" << endl;                         // 查看本次程序运行的得分统计
    cout << "   3. 回看做过的题目" << endl;                   // 按出题顺序回看
    cout << "   4. 按面积排序回看" << endl;                   // 用操作符重载排序后回看
    cout << "   5. 逐题浏览（上一题/下一题）" << endl;         // 单题翻阅
    cout << "   6. 删除一道题" << endl;                       // 演示 vector 的 erase 删除
    cout << "   7. 查看错题本文件" << endl;                   // 读取 wrong.txt
    cout << "   8. 排行榜（正确率 / 答题速度）" << endl;       // 两个维度的排名
    cout << "   9. 保存题目到文件" << endl;                   // 序列化写入 questions.txt
    cout << "  10. 从文件恢复题目" << endl;                   // 反序列化还原题目
    cout << "  11. 清空所有题目" << endl;                     // 调用 clear() 释放堆对象
    cout << "  12. 我的成绩与排名" << endl;                   // 当前用户的个人统计
    cout << "  13. 注销（返回用户管理页面）" << endl;          // 注销入口，退出当前会话
    cout << "   0. 退出系统" << endl;                         // 结束程序
    cout << "=================================" << endl;     // 分隔线
    cout << "请输入你的选择（0-13）：";                        // 输入提示，范围 0-13
}                                                             // 函数体结束

bool readInt(int &value)                                     // 安全读取整数：失败时清理流状态，防止死循环
{                                                             // 函数体开始
    if (cin >> value)                                        // 读取成功
        return true;                                         // 返回真，调用方继续处理
    if (cin.eof())                                           // 输入流结束（Ctrl+Z 或管道关闭）
        return false;                                        // 交给调用方决定退出，不在这里清标志
    cin.clear();                                             // 清除 failbit，否则之后所有读取都会立即失败
    cin.ignore(1000, '\n');                                  // 丢弃本行剩余字符，避免同一错误输入被反复读取
    return false;                                            // 本次读取失败
}                                                             // 函数体结束

bool readWord(string &value)                                 // 安全读取一个不含空格的字符串（用户名、密码）
{                                                             // 函数体开始
    if (cin >> value)                                        // 读取成功
        return true;                                         // 返回真
    if (cin.eof())                                           // 输入流结束
        return false;                                        // 交给调用方结束程序
    cin.clear();                                             // 清除错误标志
    cin.ignore(1000, '\n');                                  // 丢弃本行剩余内容
    return false;                                            // 本次读取失败
}                                                             // 函数体结束

void browseLoop(QuestionBank &bank)                          // 逐题浏览子循环：n 下一题、p 上一题、q 返回
{                                                             // 函数体开始
    if (bank.getCount() == 0)                                // 题库为空时无需浏览
    {                                                         // 分支/循环体开始
        cout << "  目前还没有出过题目。" << endl;                // 给出友好提示
        return;                                              // 直接返回主菜单
    }                                                         // 分支/循环体结束

    int cur = 0;                                             // 当前正在显示的题目下标，从第一题开始
    while (true)                                             // 浏览循环，由 q 或输入结束跳出
    {                                                         // 分支/循环体开始
        bank.browseOne(cur);                                 // 通过题库显示第 cur 题（内部走虚函数 show）
        cout << "  输入 n 下一题，p 上一题，q 返回浏览：";       // 操作提示

        char cmd;                                            // 保存用户输入的命令字符
        if (!(cin >> cmd))                                   // 读取失败（非字符输入或流结束）
        {                                                     // 分支/循环体开始
            if (cin.eof())                                   // 输入流结束
                break;                                       // 退出浏览循环
            cin.clear();                                     // 清除错误标志
            cin.ignore(1000, '\n');                          // 丢弃本行剩余内容
            continue;                                        // 重新显示当前题
        }                                                     // 分支/循环体结束

        if (cmd == 'n' || cmd == 'N')                        // 下一题（大小写都接受）
        {                                                     // 分支/循环体开始
            if (cur < bank.getCount() - 1)                   // 尚未到最后一题
                cur++;                                       // 下标后移
            else                                              // 否则分支（条件不成立）
                cout << "  已经是最后一题了。" << endl;        // 边界提示
        }                                                     // 分支/循环体结束
        else if (cmd == 'p' || cmd == 'P')                   // 上一题（大小写都接受）
        {                                                     // 分支/循环体开始
            if (cur > 0)                                     // 尚未到第一题
                cur--;                                       // 下标前移
            else                                              // 否则分支（条件不成立）
                cout << "  已经是第一题了。" << endl;          // 边界提示
        }                                                     // 分支/循环体结束
        else if (cmd == 'q' || cmd == 'Q')                   // 返回主菜单
        {                                                     // 分支/循环体开始
            break;                                           // 跳出浏览循环
        }                                                     // 分支/循环体结束
        else                                                 // 其他字符
        {                                                     // 分支/循环体开始
            cout << "  输入有误，请输入 n、p 或 q。" << endl;    // 输入容错提示
        }                                                     // 分支/循环体结束
    }                                                         // 分支/循环体结束
}                                                             // 函数体结束

int main()                                                   // 程序入口：登录门禁 + 主功能循环
{                                                             // 函数体开始
    srand((unsigned)time(0));                                // 播随机种子，整个程序只播一次，保证每题不同

    QuestionBank bank;                                       // 创建题库对象，其内含 ShapeFactory 值成员（组合关系）
    UserManager  users(USERS_FILE);                          // 创建用户管理器，构造时自动从 users.txt 读档
    cout << "      欢迎来到几何图形题库系统。" << endl;          // 欢迎语
    cout << "在这里你可以练习计算各种图形的面积和周长。" << endl;  // 功能简介

    while (true)                                             // 外层会话循环：每轮迭代代表一次完整的登录会话
    {                                                         // 分支/循环体开始
        while (!users.isLoggedIn())                          // ★门禁★ 未登录时只能停留在用户管理页面
        {                                                     // 分支/循环体开始
            showLoginMenu();                                  // 显示注册 / 登录 / 退出页面
            int c = -1;                                       // 登录页菜单选择
            if (!readInt(c))                                  // 读取失败
            {                                                 // 分支/循环体开始
                if (cin.eof())                                // 输入流结束则结束程序
                {                                             // 分支/循环体开始
                    cout << "输入结束，程序退出。" << endl;      // 退出说明
                    return 0;                                 // 正常结束
                }                                             // 分支/循环体结束
                cout << "输入有误，请输入 0 到 2 之间的数字。" << endl;  // 输入容错提示
                continue;                                     // 重新显示登录页
            }                                                 // 分支/循环体结束

            if (c == 1)                                       // 注册新用户
            {                                                 // 分支/循环体开始
                string name, pwd;                             // 待注册的用户名与密码
                cout << "请输入要注册的用户名：";                  // 提示输入用户名
                if (!readWord(name))                          // 读取用户名
                {                                             // 分支/循环体开始
                    if (cin.eof()) return 0;                  // 输入结束则退出程序
                    cout << "输入有误，请重新操作。" << endl;     // 输入容错提示
                    continue;                                 // 回到登录页
                }                                             // 分支/循环体结束
                cout << "请输入密码：";                          // 提示输入密码
                if (!readWord(pwd))                           // 读取密码
                {                                             // 分支/循环体开始
                    if (cin.eof()) return 0;                  // 输入结束则退出程序
                    cout << "输入有误，请重新操作。" << endl;     // 输入容错提示
                    continue;                                 // 回到登录页
                }                                             // 分支/循环体结束
                if (users.registerUser(name, pwd))            // 交给 UserManager 做重名校验并写入文件
                    cout << "注册成功，请选择 2 登录。" << endl;  // 注册成功后仍需登录，注册与登录分离
                else                                          // 否则分支（条件不成立）
                    cout << "注册失败：用户名可能为空或已存在。" << endl;  // 失败原因提示
            }                                                 // 分支/循环体结束
            else if (c == 2)                                  // 登录
            {                                                 // 分支/循环体开始
                string name, pwd;                             // 待校验的用户名与密码
                cout << "请输入用户名：";                        // 提示输入用户名
                if (!readWord(name))                          // 读取用户名
                {                                             // 分支/循环体开始
                    if (cin.eof()) return 0;                  // 输入结束则退出程序
                    cout << "输入有误，请重新操作。" << endl;     // 输入容错提示
                    continue;                                 // 回到登录页
                }                                             // 分支/循环体结束
                cout << "请输入密码：";                          // 提示输入密码
                if (!readWord(pwd))                           // 读取密码
                {                                             // 分支/循环体开始
                    if (cin.eof()) return 0;                  // 输入结束则退出程序
                    cout << "输入有误，请重新操作。" << endl;     // 输入容错提示
                    continue;                                 // 回到登录页
                }                                             // 分支/循环体结束
                if (users.login(name, pwd))                   // 校验通过会把 loggedIn 置为 true
                    cout << "登录成功，正在进入练习系统……" << endl;  // 门禁放行的提示
                else                                          // 否则分支（条件不成立）
                    cout << "登录失败：用户名或密码错误。" << endl;  // 失败后仍留在登录页
            }                                                 // 分支/循环体结束
            else if (c == 0)                                  // 未登录时选择退出
            {                                                 // 分支/循环体开始
                cout << "欢迎下次再来练习。" << endl;          // 告别语
                return 0;                                     // 结束程序
            }                                                 // 分支/循环体结束
            else                                              // 登录页的其他数字
            {                                                 // 分支/循环体开始
                cout << "输入有误，请输入 0 到 2 之间的数字。" << endl;  // 输入容错提示
            }                                                 // 分支/循环体结束
        }                                                     // 分支/循环体结束

        cout << endl;                                         // 空一行
        cout << "你好，" << users.currentName() << "，已进入练习系统。" << endl;  // 登录成功后的欢迎语

        bool backToLogin = false;                            // 注销标志：置真后跳出主菜单循环
        while (users.isLoggedIn() && !backToLogin)           // ★门禁★ 只有已登录状态才能执行答题等任务
        {                                                     // 分支/循环体开始
            showMainMenu(users.currentName());                // 显示登录后主菜单
            int choice = -1;                                  // 主菜单选择
            if (!readInt(choice))                             // 读取失败
            {                                                 // 分支/循环体开始
                if (cin.eof())                                // 输入流结束
                {                                             // 分支/循环体开始
                    cout << "输入结束，程序退出。" << endl;      // 退出说明
                    return 0;                                 // 正常结束
                }                                             // 分支/循环体结束
                cout << "输入有误，请输入 0 到 13 之间的数字。" << endl;  // 输入容错提示
                continue;                                     // 重新显示主菜单
            }                                                 // 分支/循环体结束

            if (choice == 1)                                  // 开始练习（门禁后的核心功能）
            {                                                 // 分支/循环体开始
                int n = 0;                                    // 本轮题数
                cout << "请问你这一次想做几道题？（建议 1-20 题）";       // 提示输入题数
                if (!readInt(n))                              // 读取题数
                {                                             // 分支/循环体开始
                    if (cin.eof())                            // 输入流结束
                    {                                         // 分支/循环体开始
                        cout << "输入结束，程序退出。" << endl;  // 退出说明
                        return 0;                             // 正常结束
                    }                                         // 分支/循环体结束
                    cout << "输入有误，请输入一个数字。" << endl;  // 输入容错提示
                    continue;                                 // 回到主菜单
                }                                             // 分支/循环体结束
                if (n <= 0)                                   // 题数必须为正
                {                                             // 分支/循环体开始
                    cout << "题数必须大于 0，请重新选择。" << endl;  // 边界提示
                    continue;                                 // 回到主菜单
                }                                             // 分支/循环体结束

                cout << endl;                                 // 空一行
                cout << "好的，开始为你出 " << n << " 道题。" << endl;  // 出题数量确认
                cout << "每道题有面积和周长两问，每问 5 分，满分 "      // 计分规则说明
                     << n * 10 << " 分。" << endl;                  // 满分 = 题数 × 10
                cout << "算出来的答案请保留两位小数，误差在 0.05 以内都算对。" << endl;  // 容差规则说明

                int start = bank.getCount();                  // 记录本轮出题前的题目总数，便于只作答新题
                int scoreBefore = bank.getTotalArea() + bank.getTotalPeri();  // 记录本轮开始前总分，用于算本轮得分
                time_t timeStart = time(0);                   // 记录答题开始时刻
                bank.makeQuestions(n);                        // 向题库追加 n 道题（内部由工厂随机创建）

                for (int i = start; i < bank.getCount(); i++) // 只遍历本轮新增的题目
                {                                             // 分支/循环体开始
                    cout << endl;                             // 每题之间空一行
                    bank.answerQuestion(i);                   // 逐题作答并判分
                }                                             // 分支/循环体结束

                time_t timeEnd = time(0);                     // 记录答题结束时刻
                int seconds = (int)(timeEnd - timeStart);     // 计算本轮用时（秒）
                if (seconds < 1)                              // 用时太短（秒级精度下可能为 0）
                    seconds = 1;                              // 至少记 1 秒，避免平均用时为 0
                int scoreThisRound =                         // 本轮得分 = 现有总分 − 之前总分
                    bank.getTotalArea() + bank.getTotalPeri() - scoreBefore;  // 续行：接上一行继续完成该语句

                cout << endl;                                 // 空一行
                cout << "这一轮做完了，下面是你的成绩：" << endl;  // 成绩提示
                bank.showStats();                             // 打印成绩汇总
                cout << "本轮用时：" << seconds << " 秒。" << endl;  // 打印本轮用时

                users.addPractice(n, scoreThisRound, seconds); // 把本轮题数、得分、用时累加到当前用户档案
                bank.saveWrongToFile(WRONG_FILE);             // 把本轮做错的题目追加写入错题本
            }                                                 // 分支/循环体结束
            else if (choice == 2)                             // 成绩汇总
            {                                                 // 分支/循环体开始
                bank.showStats();                             // 调用题库打印统计
            }                                                 // 分支/循环体结束
            else if (choice == 3)                             // 按出题顺序回看
            {                                                 // 分支/循环体开始
                cout << endl;                                 // 空一行
                bank.showAll();                               // 显示全部题目与作答
            }                                                 // 分支/循环体结束
            else if (choice == 4)                             // 按面积排序回看
            {                                                 // 分支/循环体开始
                int mode = 0;                                 // 排序方向
                cout << endl;                                 // 空一行
                cout << "你想按什么顺序看？" << endl;            // 询问排序方式
                cout << "   1. 面积从大到小" << endl;             // 降序选项
                cout << "   2. 面积从小到大" << endl;             // 升序选项
                cout << "请选择（1 或 2）：";                     // 输入提示
                if (!readInt(mode))                           // 读取排序方向
                {                                             // 分支/循环体开始
                    if (cin.eof())                            // 输入流结束
                    {                                         // 分支/循环体开始
                        cout << "输入结束，程序退出。" << endl;  // 退出说明
                        return 0;                             // 正常结束
                    }                                         // 分支/循环体结束
                    cout << "输入有误，请输入 1 或 2。" << endl;   // 输入容错提示
                    continue;                                 // 回到主菜单
                }                                             // 分支/循环体结束
                if (mode == 1)                                // 降序
                    bank.showAllSorted(true);                 // 从大到小排列
                else if (mode == 2)                           // 升序
                    bank.showAllSorted(false);                // 从小到大排列
                else                                          // 其他数字
                    cout << "输入有误，请输入 1 或 2。" << endl;   // 输入容错提示
            }                                                 // 分支/循环体结束
            else if (choice == 5)                             // 逐题浏览
            {                                                 // 分支/循环体开始
                browseLoop(bank);                             // 进入上一题/下一题子循环
            }                                                 // 分支/循环体结束
            else if (choice == 6)                             // 删除一道题
            {                                                 // 分支/循环体开始
                int idx = 0;                                  // 用户输入的题号（从 1 开始）
                cout << "请输入要删除的题号（1-" << bank.getCount() << "）：";  // 提示有效范围
                if (!readInt(idx))                            // 读取题号
                {                                             // 分支/循环体开始
                    if (cin.eof())                            // 输入流结束
                    {                                         // 分支/循环体开始
                        cout << "输入结束，程序退出。" << endl;  // 退出说明
                        return 0;                             // 正常结束
                    }                                         // 分支/循环体结束
                    cout << "输入有误。" << endl;               // 输入容错提示
                    continue;                                 // 回到主菜单
                }                                             // 分支/循环体结束
                if (bank.removeAt(idx - 1))                   // 用户题号转下标，调用 erase 删除
                    cout << "已删除第 " << idx << " 题。" << endl;  // 成功提示
                else                                          // 否则分支（条件不成立）
                    cout << "删除失败：题号无效。" << endl;     // 失败提示
            }                                                 // 分支/循环体结束
            else if (choice == 7)                             // 查看错题本文件
            {                                                 // 分支/循环体开始
                ifstream check(WRONG_FILE);                   // 先以只读方式探测文件是否存在
                if (!check)                                   // 文件不存在或打不开
                {                                             // 分支/循环体开始
                    cout << "  还没有错题记录（做错题目后会自动生成）。" << endl;  // 友好提示
                }                                             // 分支/循环体结束
                else                                          // 文件存在
                {                                             // 分支/循环体开始
                    check.close();                            // 关闭探测用的流
                    cout << "============ 错题本 ============" << endl;  // 标题
                    ifstream show(WRONG_FILE);                // 重新打开以读取内容
                    string line;                              // 保存每一行文本
                    while (getline(show, line))               // 逐行读取直到文件末尾
                        cout << line << endl;                 // 原样输出该行
                    show.close();                             // 关闭文件流
                    cout << "================================" << endl;  // 结束分隔线
                }                                             // 分支/循环体结束
            }                                                 // 分支/循环体结束
            else if (choice == 8)                             // 排行榜
            {                                                 // 分支/循环体开始
                users.showRanking();                          // 打印正确率榜与速度榜
            }                                                 // 分支/循环体结束
            else if (choice == 9)                             // 保存题目到文件
            {                                                 // 分支/循环体开始
                if (bank.saveToFile(QUESTIONS_FILE))          // 调用序列化保存
                    cout << "已保存 " << bank.getCount() << " 道题到文件。" << endl;  // 成功提示
                else                                          // 否则分支（条件不成立）
                    cout << "保存失败。" << endl;              // 失败提示
            }                                                 // 分支/循环体结束
            else if (choice == 10)                            // 从文件恢复题目
            {                                                 // 分支/循环体开始
                if (bank.loadFromFile(QUESTIONS_FILE))        // 调用反序列化恢复
                    cout << "已从文件恢复 " << bank.getCount() << " 道题。" << endl;  // 成功提示
                else                                          // 否则分支（条件不成立）
                    cout << "恢复失败：文件不存在或格式错误。" << endl;  // 失败提示
            }                                                 // 分支/循环体结束
            else if (choice == 11)                            // 清空所有题目
            {                                                 // 分支/循环体开始
                bank.clear();                                 // 释放堆上图形对象并清空各平行 vector
                cout << "已清空所有题目，可以重新开始啦。" << endl;  // 清空提示
            }                                                 // 分支/循环体结束
            else if (choice == 12)                            // 我的成绩与排名
            {                                                 // 分支/循环体开始
                users.showMyStats();                          // 显示当前用户成绩及两个榜上的名次
            }                                                 // 分支/循环体结束
            else if (choice == 13)                            // 注销：关闭门禁并回到用户管理页面
            {                                                 // 分支/循环体开始
                users.logout();                               // 把 loggedIn 置为 false，门禁重新生效
                bank.clear();                                 // 清空本会话题目，避免切换账号后看到别人的作答
                backToLogin = true;                           // 置位标志，跳出主菜单循环
                cout << "已注销，当前会话的题目已清空，返回用户管理页面。" << endl;  // 注销说明
            }                                                 // 分支/循环体结束
            else if (choice == 0)                             // 退出系统
            {                                                 // 分支/循环体开始
                cout << "欢迎下次再来练习。" << endl;          // 告别语
                return 0;                                     // 结束程序
            }                                                 // 分支/循环体结束
            else                                              // 主菜单的其他数字
            {                                                 // 分支/循环体开始
                cout << "输入有误，请输入 0 到 13 之间的数字。" << endl;  // 输入容错提示
            }                                                 // 分支/循环体结束
        }                                                     // 分支/循环体结束

        cout << endl;                                         // 一轮会话结束，空一行后重新显示登录页
        cout << "----- 已返回用户管理页面 -----" << endl;        // 提示即将回到注册/登录界面
    }                                                         // 分支/循环体结束

    return 0;                                                 // 保持 main 返回 int 的完整性（循环内已 return）
}                                                             // 函数体结束
