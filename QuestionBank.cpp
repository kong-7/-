#define _CRT_SECURE_NO_WARNINGS                            // 关闭 MSVC 的 C4996 警告

#include "QuestionBank.h"                                 // 包含本类声明（内含 Graph.h 与 ShapeFactory.h）
#include <iostream>                                        // 标准输入输出：cin、cout
#include <iomanip>                                         // 格式控制：fixed、setprecision
#include <cstdlib>                                         // 通用工具头文件
#include <cmath>                                           // fabs：判分时比较浮点误差
#include <fstream>                                         // 文件流：保存、恢复、错题本
using namespace std;                                       // 引入标准命名空间

const int    SCORE_PER_ITEM = 5;                          // 每问 5 分：面积 5 分 + 周长 5 分
const double EPS            = 0.05;                       // 判分容差：误差不超过 0.05 即算正确

QuestionBank::QuestionBank()                               // 构造：只初始化统计值，vector 自动为空
{                                                             // 函数体开始
    totalArea = 0;                                         // 面积得分合计清零
    totalPeri = 0;                                         // 周长得分合计清零
}                                                          // 结束

QuestionBank::~QuestionBank()                              // 析构：负责释放所有 new 出来的图形对象
{                                                             // 函数体开始
    for (unsigned int i = 0; i < items.size(); i++)        // 遍历统一容器
        delete items[i];                                   // 通过基类指针删除；虚析构保证派生类析构被调用
    items.clear();                                         // 清空指针数组，避免悬空指针
}                                                          // 结束：这就是「组合」中整体负责部分生命周期的判据

void QuestionBank::clear()                                 // 清空全部题目与统计，供菜单「清空」与注销时调用
{                                                             // 函数体开始
    for (unsigned int i = 0; i < items.size(); i++)        // 先逐个释放堆对象
        delete items[i];                                   // delete 基类指针，走虚析构
    items.clear();                                         // 清空题目指针
    userAreas.clear();                                     // 清空学生的面积答案
    userPeris.clear();                                     // 清空学生的周长答案
    areaScores.clear();                                    // 清空面积得分
    periScores.clear();                                    // 清空周长得分
    totalArea = 0;                                         // 总分归零
    totalPeri = 0;                                         // 总分归零
}                                                          // 结束：五个平行 vector 必须同步清空，否则下标会错位

void QuestionBank::makeQuestion()                          // 出一道题：题库完全不认识具体图形类
{                                                             // 函数体开始
    items.push_back(factory.createRandomShape());          // 只向组合成员工厂要一个 Graph*，依赖倒置的落点
    userAreas.push_back(-1);                               // -1 表示该题尚未作答
    userPeris.push_back(-1);                               // 同上
    areaScores.push_back(0);                               // 初始面积得分 0
    periScores.push_back(0);                               // 初始周长得分 0
}                                                          // 结束：一行代码完成出题，新增图形无需改这里

void QuestionBank::makeQuestions(int n)                    // 出 n 道题
{                                                             // 函数体开始
    for (int i = 0; i < n; i++)                            // 循环 n 次
        makeQuestion();                                    // 每次调用上面的单题生成
}                                                          // 结束：复用已有方法，不重复写逻辑

void QuestionBank::answerQuestion(int index)               // 作答并判分：全程通过基类指针调用虚函数
{                                                             // 函数体开始
    if (index < 0 || index >= (int)items.size())           // 下标越界检查
    {                                                         // 分支/循环体开始
        cout << "  题目编号无效！" << endl;                   // 友好提示
        return;                                            // 提前返回，防御式编程
    }                                                         // 分支/循环体结束

    Graph *p = items[index];                               // 静态类型是 Graph*，动态类型运行时才确定
    double rightArea = p->area();                          // 通过虚函数从题目对象读出标准答案（读缓存，非现算）
    double rightPeri = p->perimeter();                     // 同上读周长
    double ua, up;                                         // 学生输入的两个答案

    cout << "第 " << index + 1 << " 题：这是一个" << p->typeName() << "。" << endl;  // 虚函数报出图形名，无类型判断
    p->showParameters();                                   // 虚函数给出尺寸，各图形格式不同且绝不泄露答案

    cout << "  请计算它的面积：";                            // 提示输入面积
    if (!(cin >> ua))                                      // 读取失败（例如输入了字母或流结束）
    {                                                         // 分支/循环体开始
        cin.clear();                                        // 清除错误标志，否则后续读取全部立即失败
        cin.ignore(1000, '\n');                            // 丢弃本行剩余字符，避免死循环
        ua = -1.0;                                         // 记为无效答案，判 0 分
    }                                                         // 分支/循环体结束

    cout << "  请计算它的周长：";                            // 提示输入周长
    if (!(cin >> up))                                      // 读取失败
    {                                                         // 分支/循环体开始
        cin.clear();                                        // 清除错误标志
        cin.ignore(1000, '\n');                            // 丢弃本行剩余字符
        up = -1.0;                                         // 记为无效答案
    }                                                         // 分支/循环体结束

    userAreas[index] = ua;                                 // 登记学生面积答案
    userPeris[index] = up;                                 // 登记学生周长答案

    if (fabs(ua - rightArea) <= EPS)                       // 面积误差在容差内
        areaScores[index] = SCORE_PER_ITEM;                // 得 5 分
    else                                                   // 超出容差
        areaScores[index] = 0;                             // 得 0 分

    if (fabs(up - rightPeri) <= EPS)                       // 周长误差在容差内
        periScores[index] = SCORE_PER_ITEM;                // 得 5 分
    else                                                   // 超出容差
        periScores[index] = 0;                             // 得 0 分

    totalArea = 0;                                         // 重新累加前先清零
    totalPeri = 0;                                         // 同上
    for (unsigned int i = 0; i < items.size(); i++)        // 遍历所有题目
    {                                                         // 分支/循环体开始
        totalArea = totalArea + areaScores[i];             // 累加面积得分
        totalPeri = totalPeri + periScores[i];             // 累加周长得分
    }                                                         // 分支/循环体结束

    cout << "  正确答案：面积 " << fixed << setprecision(2) << rightArea  // 答完才公布答案，符合真实考试流程
         << "，周长 " << rightPeri << endl;                 // 续行：打印正确答案周长

    if (areaScores[index] > 0)                             // 面积答对
        cout << "  面积答对了，得 " << areaScores[index] << " 分。" << endl;  // 得分提示
    else                                                   // 面积答错
        cout << "  面积答错了，得 0 分。" << endl;           // 0 分提示

    if (periScores[index] > 0)                             // 周长答对
        cout << "  周长答对了，得 " << periScores[index] << " 分。" << endl;  // 得分提示
    else                                                   // 周长答错
        cout << "  周长答错了，得 0 分。" << endl;           // 0 分提示
}                                                          // 结束：题库里没有标准答案字段，答案由题目对象自己保存

int QuestionBank::getCount() const      { return (int)items.size(); }      // 返回题目数；size() 返回无符号，转成 int
int QuestionBank::getTotalArea() const  { return totalArea; }               // 返回面积得分合计
int QuestionBank::getTotalPeri() const  { return totalPeri; }               // 返回周长得分合计
const Graph *QuestionBank::getItem(int index) const { return items[index]; } // 返回只读基类指针，调用方仍可动态联编

double QuestionBank::getAverage() const                    // 计算平均每题得分
{                                                             // 分支/循环体开始
    if (items.empty())                                     // 没有题目时避免除以 0
        return 0.0;                                        // 返回 0
    return (totalArea + totalPeri) / (double)items.size(); // 总得分除以题数
}                                                          // 结束

int QuestionBank::getFullScore() const                     // 满分 = 题数 × 每问 5 分 × 两问
{                                                             // 函数体开始
    return (int)items.size() * SCORE_PER_ITEM * 2;         // 每题满分 10 分
}                                                          // 结束

void QuestionBank::showAll() const                         // 按出题顺序回看全部题目
{                                                             // 函数体开始
    if (items.empty())                                     // 题库为空
    {                                                         // 分支/循环体开始
        cout << "  目前还没有出过题目。" << endl;             // 友好提示
        return;                                            // 提前返回
    }                                                         // 分支/循环体结束

    cout << fixed << setprecision(2);                      // 两位小数
    for (unsigned int i = 0; i < items.size(); i++)        // 遍历每道题
    {                                                         // 分支/循环体开始
        cout << "----------------------------------------" << endl;  // 分隔线
        cout << "第 " << i + 1 << " 题" << endl;             // 题号
        items[i]->show();                                   // 虚函数：跳到对应子类的 show()，显示类型、尺寸、答案

        cout << "  你的答案：面积 " << userAreas[i]          // 打印学生作答
             << "，周长 " << userPeris[i] << endl;           // 续行：周长的作答
        cout << "  得分：面积 " << areaScores[i]             // 打印得分
             << " 分，周长 " << periScores[i] << " 分" << endl;  // 续行：周长得分
    }                                                         // 分支/循环体结束
    cout << "========================================" << endl;  // 结束分隔线
}                                                          // 结束：整个函数没有一处 if 判断图形类型

void QuestionBank::showAllSorted(bool bigFirst) const       // 按面积排序后回看：操作符重载的落地场景
{                                                             // 函数体开始
    if (items.empty())                                     // 题库为空
    {                                                         // 分支/循环体开始
        cout << "  目前还没有出过题目。" << endl;             // 友好提示
        return;                                            // 提前返回
    }                                                         // 分支/循环体结束

    vector<int> order;                                     // 存下标而非对象，排序时只交换下标
    for (unsigned int i = 0; i < items.size(); i++)        // 初始化为 0,1,2...
        order.push_back((int)i);                           // push_back 逐个加入

    for (unsigned int i = 0; i + 1 < order.size(); i++)    // 冒泡排序外层
    {                                                         // 分支/循环体开始
        for (unsigned int j = 0; j + 1 < order.size() - i; j++)  // 冒泡排序内层
        {                                                     // 分支/循环体开始
            bool needSwap = false;                         // 本轮是否需要交换

            if (bigFirst)                                  // 从大到小
            {                                                 // 分支/循环体开始
                if (*items[order[j]] < *items[order[j + 1]])  // 用重载的 operator< 比较面积
                    needSwap = true;                       // 前小后大则交换
            }                                                 // 分支/循环体结束
            else                                           // 从小到大
            {                                                 // 分支/循环体开始
                if (*items[order[j]] > *items[order[j + 1]])  // 用重载的 operator> 比较面积
                    needSwap = true;                       // 前大后小则交换
            }                                                 // 分支/循环体结束

            if (needSwap)                                  // 需要交换
            {                                                 // 分支/循环体开始
                int temp = order[j];                       // 暂存左下标
                order[j] = order[j + 1];                   // 左换成右
                order[j + 1] = temp;                       // 右换成暂存的左
            }                                                 // 分支/循环体结束
        }                                                     // 分支/循环体结束
    }                                                         // 分支/循环体结束

    cout << "题目已按面积" << (bigFirst ? "从大到小" : "从小到大") << "排列：" << endl;  // 打印排序方向
    cout << fixed << setprecision(2);                      // 两位小数

    for (unsigned int k = 0; k < order.size(); k++)        // 按排好的下标顺序输出
    {                                                         // 分支/循环体开始
        int i = order[k];                                  // 取出原题号

        cout << "----------------------------------------" << endl;  // 分隔线
        cout << "第 " << k + 1 << " 位（原第 " << i + 1 << " 题）" << endl;  // 名次与原始题号
        items[i]->show();                                   // 虚函数显示该题

        cout << "  你的答案：面积 " << userAreas[i]          // 学生作答
             << "，周长 " << userPeris[i] << endl;           // 续行：周长作答
        cout << "  得分：面积 " << areaScores[i]             // 得分
             << " 分，周长 " << periScores[i] << " 分" << endl;  // 续行：周长得分

        if (k > 0 && (*items[order[k - 1]] == *items[i]))   // 与上一题面积相同
            cout << "  （这一题的面积和上一题一样大）" << endl;  // 用重载的 operator== 标注
    }                                                         // 分支/循环体结束
    cout << "========================================" << endl;  // 结束分隔线
}                                                          // 结束：四个操作符重载在这里都有实际用途

void QuestionBank::showStats() const                        // 打印成绩汇总
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 两位小数
    cout << "================ 成绩汇总 ================" << endl;  // 标题
    cout << "练习题目总数：" << items.size() << " 题" << endl;  // 题数
    cout << "面积得分合计：" << totalArea << " 分" << endl;   // 面积总分
    cout << "周长得分合计：" << totalPeri << " 分" << endl;   // 周长总分
    cout << "总得分：" << (totalArea + totalPeri) << " 分" << endl;  // 合计
    cout << "满    分：" << getFullScore() << " 分" << endl;  // 满分
    cout << "平均每题得分：" << getAverage() << " 分" << endl;  // 平均分
    cout << "==========================================" << endl;  // 结束分隔线
}                                                          // 结束

bool QuestionBank::removeAt(int index)                     // 删除一道题：演示 vector 的 erase(begin()+i)
{                                                             // 函数体开始
    if (index < 0 || index >= (int)items.size())           // 下标越界
        return false;                                       // 返回失败，由调用方提示

    delete items[index];                                   // 先释放堆上的图形对象，否则 erase 后会内存泄漏
    items.erase(items.begin() + index);                    // 用迭代器删除题目指针
    userAreas.erase(userAreas.begin() + index);            // 同步删学生面积答案
    userPeris.erase(userPeris.begin() + index);            // 同步删学生周长答案
    areaScores.erase(areaScores.begin() + index);          // 同步删面积得分
    periScores.erase(periScores.begin() + index);          // 同步删周长得分

    totalArea = 0;                                         // 总分重新累加前清零
    totalPeri = 0;                                         // 同上
    for (unsigned int i = 0; i < items.size(); i++)        // 遍历剩余题目
    {                                                         // 分支/循环体开始
        totalArea += areaScores[i];                         // 累加面积得分
        totalPeri += periScores[i];                         // 累加周长得分
    }                                                         // 分支/循环体结束
    return true;                                           // 删除成功
}                                                          // 结束：五个平行 vector 必须同步 erase，否则数据错位

void QuestionBank::browseOne(int index) const              // 只显示一道题，供「上一题/下一题」浏览使用
{                                                             // 函数体开始
    if (index < 0 || index >= (int)items.size())           // 下标越界
        return;                                            // 静默返回，由调用方保证范围

    cout << "--------- 第 " << index + 1 << " / " << items.size() << " 题 ---------" << endl;  // 进度提示
    items[index]->show();                                   // 虚函数显示该题
    cout << "  你的答案：面积 " << userAreas[index]          // 学生作答
         << "，周长 " << userPeris[index] << endl;           // 续行：周长作答
    cout << "  得分：面积 " << areaScores[index]             // 得分
         << " 分，周长 " << periScores[index] << " 分" << endl;  // 续行：周长得分
}                                                          // 结束

bool QuestionBank::saveToFile(const char *filename) const   // 序列化：把全部题目写入文件
{                                                             // 函数体开始
    ofstream out(filename);                                 // 以写方式打开文件
    if (!out)                                               // 打开失败
        return false;                                       // 返回失败

    for (unsigned int i = 0; i < items.size(); i++)         // 遍历每道题
    {                                                         // 分支/循环体开始
        Graph *p = items[i];                                // 取出基类指针
        out << p->typeCode() << " ";                        // 先写类型码，标明该用哪个类还原
        p->saveData(out);                                   // 虚函数：各子类自己写自己的参数（1 到 5 个不等）
        out << " " << userAreas[i] << " " << userPeris[i]   // 再写学生答案与得分
            << " " << areaScores[i] << " " << periScores[i] << endl;  // 续行：两个得分并换行
    }                                                         // 分支/循环体结束
    out.close();                                            // 关闭文件流
    return true;                                            // 保存成功
}                                                          // 结束：题库零类型判断，靠虚函数完成多态序列化

bool QuestionBank::loadFromFile(const char *filename)      // 反序列化：从文件恢复题目
{                                                             // 函数体开始
    ifstream in(filename);                                  // 以读方式打开文件
    if (!in)                                                // 文件不存在或打不开
        return false;                                       // 返回失败

    clear();                                                // 先清空现有题目，避免重复叠加

    int code;                                               // 每行开头的类型码
    double ua, up;                                          // 学生答案
    int as, ps;                                             // 两个得分

    while (in >> code)                                      // 逐行读类型码，读到文件末尾自动停止
    {                                                         // 分支/循环体开始
        Graph *p = factory.createByTypeCode(code);          // 工厂按类型码造一个空壳派生对象
        p->loadData(in);                                    // 虚函数：对象自己读回参数并重算答案
        in >> ua >> up >> as >> ps;                         // 继续读学生答案与得分
        if (!in)                                            // 该行数据不完整（文件损坏）
        {                                                     // 分支/循环体开始
            delete p;                                       // 释放半成品对象
            break;                                          // 停止恢复
        }                                                     // 分支/循环体结束

        items.push_back(p);                                 // 题目指针入容器
        userAreas.push_back(ua);                            // 面积答案入平行数组
        userPeris.push_back(up);                            // 周长答案入平行数组
        areaScores.push_back(as);                           // 面积得分入平行数组
        periScores.push_back(ps);                           // 周长得分入平行数组
    }                                                         // 分支/循环体结束
    in.close();                                             // 关闭文件流

    totalArea = 0;                                          // 重新统计总分前清零
    totalPeri = 0;                                          // 同上
    for (unsigned int i = 0; i < items.size(); i++)         // 遍历恢复出的题目
    {                                                         // 分支/循环体开始
        totalArea += areaScores[i];                          // 累加面积得分
        totalPeri += periScores[i];                          // 累加周长得分
    }                                                         // 分支/循环体结束
    return true;                                            // 恢复成功
}                                                          // 结束：回答思考题「如何同时保存基类与派生类对象」

void QuestionBank::saveWrongToFile(const char *filename) const  // 把做错的题目追加写入错题本
{                                                             // 函数体开始
    ofstream out(filename, ios::app);                       // app 模式：追加而非覆盖，保留历史错题
    if (!out)                                               // 打开失败
        return;                                             // 静默返回

    for (unsigned int i = 0; i < items.size(); i++)         // 遍历全部题目
    {                                                         // 分支/循环体开始
        if (areaScores[i] == 0 || periScores[i] == 0)       // 面积或周长任一答错
        {                                                     // 分支/循环体开始
            Graph *p = items[i];                            // 取出基类指针
            out << p->typeName() << " ";                    // 虚函数写图形名
            p->saveData(out);                               // 虚函数写该题的尺寸参数
            out << " | 你的答案：" << userAreas[i] << " " << userPeris[i]  // 写学生作答
                << " | 正确答案：" << fixed << setprecision(2)  // 续行：写正确答案标题
                << p->area() << " " << p->perimeter() << endl;  // 续行：虚函数取正确答案并换行
        }                                                     // 分支/循环体结束
    }                                                         // 分支/循环体结束
    out.close();                                            // 关闭文件流
}                                                          // 结束：错题本同样不依赖任何具体图形类名
