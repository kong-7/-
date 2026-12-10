#define _CRT_SECURE_NO_WARNINGS                            // 关闭 MSVC 的 C4996 警告，避免 SDL 检查把 C 风格函数升级为错误

#include "Graph.h"                                         // 包含抽象基类声明，实现文件必须知道类的完整定义
#include <iostream>                                        // 标准输出：show() 里用 cout
#include <iomanip>                                         // 格式控制：fixed、setprecision
#include <cmath>                                           // fabs：operator== 里做浮点误差比较
using namespace std;                                       // 引入标准命名空间，课程代码常用写法

Graph::Graph()                                             // 默认构造实现
{                                                             // 函数体开始
    areaValue = 0.0;                                       // 面积缓存清零
    periValue = 0.0;                                       // 周长缓存清零
}                                                          // 默认构造结束

Graph::Graph(double a, double p)                           // 重载构造实现：供派生类初始化列表调用
{                                                             // 函数体开始
    areaValue = a;                                         // 接收派生类算好的面积
    periValue = p;                                         // 接收派生类算好的周长
}                                                          // 重载构造结束

Graph::~Graph()                                            // 虚析构实现（空函数体，但 virtual 关键字是关键）
{                                                             // 函数体开始
}                                                          // 析构结束：不加 virtual 时 delete 基类指针会跳过派生类析构

void Graph::show() const                                   // 基类提供的默认显示实现：只确定流程，不确定数据
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 统一保留两位小数输出
    cout << "图形类型：" << typeName() << endl;              // 调虚函数 typeName()：运行时会跳到子类版本
    cout << "面积：" << area() << "   周长：" << perimeter() << endl;  // 调两个虚函数：同样是动态联编
}                                                          // show 结束：这种「基类定流程、子类填数据」是非虚接口惯用法

bool Graph::operator<(const Graph &other) const            // 小于号重载：比较两个图形的面积
{                                                             // 函数体开始
    return area() < other.area();                          // 内部调虚函数 area()，一份代码服务全部五个子类
}                                                          // 结束：operator< 自身非虚（静态联编），里面 area() 是动态联编

bool Graph::operator>(const Graph &other) const            // 大于号重载：比较两个图形的面积
{                                                             // 函数体开始
    return area() > other.area();                          // 同样通过虚函数取面积，不做任何类型判断
}                                                          // 结束：故意不写成虚函数，避免五个子类各自重写一遍

bool Graph::operator==(const Graph &other) const           // 等号重载：判断两个图形面积是否相同
{                                                             // 函数体开始
    return fabs(area() - other.area()) < 1e-9;             // 浮点比较不能直接 ==，用极小容差判断相等
}                                                          // 结束：排序后相邻同面积题目会用它标注「一样大」

bool Graph::operator!=(const Graph &other) const           // 不等号重载
{                                                             // 函数体开始
    return !(*this == other);                              // 直接复用 operator== 取反，减少重复代码
}                                                          // 结束：四个操作符构成完整的比较接口
