#ifndef GRAPH_H                                                // 头文件守卫：防止同一编译单元内重复包含本头文件
#define GRAPH_H                                                // 定义守卫宏，与 #ifndef 配套使用

#include <fstream>                                             // 文件流：下面三个序列化虚函数的参数类型要用到它

class Graph                                                    // 抽象基类：为所有图形定义统一接口，本身不能实例化
{                                                             // 类体开始
protected:                                                     // protected：子类可直接访问，类外不能访问（封装）
    double areaValue;                                          // 面积缓存：派生类构造时写入，area() 只读它，不再现算
    double periValue;                                          // 周长缓存：同上，体现「子类复用父类数据成员」

public:                                                        // 公有接口：题库只通过这一层与图形对象打交道
    Graph();                                                   // 默认构造：把两个缓存值清零
    Graph(double a, double p);                                 // 重载构造：派生类用初始化列表传入算好的面积与周长
    virtual ~Graph();                                          // 虚析构：保证通过 Graph* 删除时派生类析构被调用

    virtual double area() const = 0;                           // 纯虚函数：算面积，基类不会算，强制子类实现
    virtual double perimeter() const = 0;                      // 纯虚函数：算周长，同上
    virtual const char *typeName() const = 0;                  // 纯虚函数：返回中文图形名，基类不知道自己叫什么
    virtual void show() const;                                 // 虚函数：基类给出默认实现，子类可选覆盖以增强
    virtual void showParameters() const = 0;                   // 纯虚函数：显示尺寸，基类不知道各图形有几个参数

    virtual int  typeCode() const = 0;                         // 纯虚函数：返回类型码 0-4，存文件时标识该用哪个类还原
    virtual void saveData(std::ofstream &out) const = 0;       // 纯虚函数：各子类自己写出自己的尺寸参数
    virtual void loadData(std::ifstream &in) = 0;              // 纯虚函数：各子类自己读回参数并重算面积周长

    bool operator<(const Graph &other) const;                  // 操作符重载：按面积比较大小，供排序回看使用
    bool operator>(const Graph &other) const;                  // 操作符重载：按面积比较大小，供排序回看使用
    bool operator==(const Graph &other) const;                 // 操作符重载：判断两题面积是否相等（带浮点容差）
    bool operator!=(const Graph &other) const;                 // 操作符重载：复用 == 取反，避免重复写比较逻辑
};                                                             // Graph 类定义结束

#endif                                                         // 结束头文件守卫
