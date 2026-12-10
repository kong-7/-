#ifndef QUESTIONBANK_H                                     // 头文件守卫：防止重复包含
#define QUESTIONBANK_H                                     // 定义守卫宏

#include "Graph.h"                                        // 依赖抽象基类 Graph（依赖倒置：只认抽象）
#include "ShapeFactory.h"                                 // 组合工厂成员，需要完整类型
#include <vector>                                         // vector 容器：统一存放题目与各平行数组
using namespace std;                                       // 引入标准命名空间

class QuestionBank                                        // 题库类：管理出题、作答、判分、统计与文件存取
{                                                             // 类体开始
private:                                                   // 私有成员：外部只能通过公有方法访问（封装）
    ShapeFactory factory;                                  // 值成员：与工厂构成组合关系，生命周期由题库掌管
    vector<Graph *> items;                                 // 统一容器：存基类指针，避免对象切片并支持多态
    vector<double>  userAreas;                             // 平行数组：学生填写的面积答案
    vector<double>  userPeris;                             // 平行数组：学生填写的周长答案
    vector<int>     areaScores;                            // 平行数组：每题面积得分
    vector<int>     periScores;                            // 平行数组：每题周长得分

    int totalArea;                                         // 面积得分合计
    int totalPeri;                                         // 周长得分合计

public:                                                    // 公有接口：main 只调用这些方法
    QuestionBank();                                        // 构造：总分清零
    ~QuestionBank();                                       // 析构：逐个 delete 题目对象，释放堆内存

    void clear();                                          // 清空所有题目与统计，同时释放堆对象

    void    makeQuestion();                                // 出一道题：向工厂要一个随机图形
    void    makeQuestions(int n);                          // 出 n 道题：循环调用 makeQuestion
    void    answerQuestion(int index);                     // 作答并判分：通过基类指针动态调用虚函数

    int    getCount() const;                               // 返回题目总数
    int    getTotalArea() const;                           // 返回面积得分合计
    int    getTotalPeri() const;                           // 返回周长得分合计
    int    getFullScore() const;                           // 返回满分（题数 × 5 × 2）
    double getAverage() const;                             // 返回平均每题得分
    const Graph *getItem(int index) const;                 // 返回只读基类指针，调用方仍可触发动态联编

    void showAll() const;                                  // 按出题顺序回看全部题目
    void showAllSorted(bool bigFirst) const;               // 用操作符重载按面积排序后回看
    void showStats() const;                                // 打印成绩汇总

    bool removeAt(int index);                              // 删除一道题：演示 vector 的 erase 与迭代器
    void browseOne(int index) const;                       // 只显示一道题，供逐题浏览使用

    bool saveToFile(const char *filename) const;           // 序列化：把题目写入文件
    bool loadFromFile(const char *filename);               // 反序列化：从文件恢复题目
    void saveWrongToFile(const char *filename) const;      // 把做错的题目追加写入错题本
};                                                         // QuestionBank 类定义结束

#endif                                                     // 结束头文件守卫
