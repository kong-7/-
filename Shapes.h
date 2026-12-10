#ifndef SHAPES_H                                           // 头文件守卫：防止重复包含
#define SHAPES_H                                           // 定义守卫宏

#include "Graph.h"                                         // 五个派生类都要公有继承 Graph

class Square : public Graph                                // 正方形：公有继承抽象基类 Graph
{                                                             // 类体开始
private:                                                   // private：正方形自己的数据对外隐藏（封装）
    double side;                                           // 边长：基类完全不知道正方形只需要一个数

public:                                                    // 公有接口
    Square();                                              // 默认构造：边长置 0
    Square(double s);                                      // 带参构造：初始化列表调 Graph(面积, 周长)
    ~Square() override;                                    // 析构：override 表示覆盖基类虚析构

    double area() const override;                          // 覆盖纯虚函数：返回缓存的面积
    double perimeter() const override;                     // 覆盖纯虚函数：返回缓存的周长
    const char *typeName() const override;                 // 覆盖纯虚函数：返回「正方形」
    void show() const override;                            // 覆盖虚函数：在基类版本上补充边长信息
    void showParameters() const override;                  // 覆盖纯虚函数：只显示边长，绝不泄露答案

    int  typeCode() const override;                        // 覆盖纯虚函数：返回类型码 0
    void saveData(std::ofstream &out) const override;      // 覆盖纯虚函数：写出 1 个参数（边长）
    void loadData(std::ifstream &in) override;             // 覆盖纯虚函数：读回边长并重算面积周长

    double getSide() const;                                // 子类自己新增的 getter，基类没有
};                                                         // Square 类定义结束

class Rectangle : public Graph                             // 长方形：同样公有继承 Graph
{                                                             // 类体开始
private:                                                   // 自己的尺寸成员
    double width;                                          // 宽
    double height;                                         // 高

public:                                                    // 公有接口
    Rectangle();                                           // 默认构造
    Rectangle(double w, double h);                         // 带参构造：把 w*h、2(w+h) 传给基类
    ~Rectangle() override;                                 // 虚析构的覆盖

    double area() const override;                          // 覆盖：面积
    double perimeter() const override;                     // 覆盖：周长
    const char *typeName() const override;                 // 覆盖：返回「长方形」
    void show() const override;                            // 覆盖：显示宽与高
    void showParameters() const override;                  // 覆盖：只显示宽和高

    int  typeCode() const override;                        // 覆盖：返回类型码 1
    void saveData(std::ofstream &out) const override;      // 覆盖：写出 2 个参数
    void loadData(std::ifstream &in) override;             // 覆盖：读回 2 个参数并重算

    double getWidth() const;                               // 子类新增 getter：宽
    double getHeight() const;                              // 子类新增 getter：高
};                                                         // Rectangle 类定义结束

class Circle : public Graph                                // 圆形：公有继承 Graph
{                                                             // 类体开始
private:                                                   // 自己的尺寸成员
    double radius;                                         // 半径

public:                                                    // 公有接口
    Circle();                                              // 默认构造
    Circle(double r);                                      // 带参构造：把 πr²、2πr 传给基类
    ~Circle() override;                                    // 虚析构的覆盖

    double area() const override;                          // 覆盖：面积
    double perimeter() const override;                     // 覆盖：周长
    const char *typeName() const override;                 // 覆盖：返回「圆形」
    void show() const override;                            // 覆盖：显示半径
    void showParameters() const override;                  // 覆盖：只显示半径

    int  typeCode() const override;                        // 覆盖：返回类型码 2
    void saveData(std::ofstream &out) const override;      // 覆盖：写出 1 个参数（半径）
    void loadData(std::ifstream &in) override;             // 覆盖：读回半径并重算

    double getRadius() const;                              // 子类新增 getter：半径
};                                                         // Circle 类定义结束

class Triangle : public Graph                              // 三角形：公有继承 Graph，是唯一有特殊校验的子类
{                                                             // 类体开始
private:                                                   // 自己的尺寸成员
    double sideA;                                          // 第一条边
    double sideB;                                          // 第二条边
    double sideC;                                          // 第三条边

public:                                                    // 公有接口
    Triangle();                                            // 默认构造：三边置 0
    Triangle(double a, double b, double c);                // 带参构造：需先判合法，故不能进初始化列表
    ~Triangle() override;                                  // 虚析构的覆盖

    bool isValid() const;                                  // 子类独有：三边关系校验（任意两边之和大于第三边）
    double area() const override;                          // 覆盖：返回海伦公式算出的面积
    double perimeter() const override;                     // 覆盖：返回三边之和
    const char *typeName() const override;                 // 覆盖：返回「三角形」
    void show() const override;                            // 覆盖：显示三条边
    void showParameters() const override;                  // 覆盖：只显示三条边

    int  typeCode() const override;                        // 覆盖：返回类型码 3
    void saveData(std::ofstream &out) const override;      // 覆盖：写出 3 个参数
    void loadData(std::ifstream &in) override;             // 覆盖：读回三边、校验并重算

    double getSideA() const;                               // 子类新增 getter：边 A
    double getSideB() const;                               // 子类新增 getter：边 B
    double getSideC() const;                               // 子类新增 getter：边 C
};                                                         // Triangle 类定义结束

class Trapezoid : public Graph                             // 梯形：公有继承 Graph，参数最多的子类
{                                                             // 类体开始
private:                                                   // 自己的尺寸成员
    double upper;                                          // 上底
    double lower;                                          // 下底
    double height;                                         // 高
    double left;                                           // 左腰
    double right;                                          // 右腰

public:                                                    // 公有接口
    Trapezoid();                                           // 默认构造：五个尺寸置 0
    Trapezoid(double u, double l, double h, double le, double ri);  // 带参构造：面积周长传给基类
    ~Trapezoid() override;                                 // 虚析构的覆盖

    double area() const override;                          // 覆盖：返回 (上底+下底)×高/2
    double perimeter() const override;                     // 覆盖：返回四边之和
    const char *typeName() const override;                 // 覆盖：返回「梯形」
    void show() const override;                            // 覆盖：显示五个尺寸
    void showParameters() const override;                  // 覆盖：只显示五个尺寸

    int  typeCode() const override;                        // 覆盖：返回类型码 4
    void saveData(std::ofstream &out) const override;      // 覆盖：写出 5 个参数
    void loadData(std::ifstream &in) override;             // 覆盖：读回 5 个参数并重算

    double getUpper() const;                               // 子类新增 getter：上底
    double getLower() const;                               // 子类新增 getter：下底
    double getHeight() const;                              // 子类新增 getter：高
};                                                         // Trapezoid 类定义结束

#endif                                                     // 结束头文件守卫
