#define _CRT_SECURE_NO_WARNINGS                            // 关闭 MSVC 的 C4996 警告

#include "Shapes.h"                                        // 包含五个派生类的声明
#include <iostream>                                        // 标准输出：各 show/showParameters 用 cout
#include <iomanip>                                         // 格式控制：fixed、setprecision
#include <cmath>                                           // sqrt：三角形海伦公式要开平方
using namespace std;                                       // 引入标准命名空间

const double PI = 3.14159265358979;                       // 圆周率常量：圆形面积与周长公式使用

Square::Square()                                           // 正方形默认构造
{                                                             // 函数体开始
    side = 0.0;                                            // 边长清零；进入函数体前编译器已自动调用 Graph()
}                                                          // 结束：体现「派生类构造前先构造基类子对象」

Square::Square(double s) : Graph(s * s, 4.0 * s)           // 带参构造：初始化列表直接调用基类重载构造
{                                                             // 函数体开始
    side = s;                                              // 再把边长存入子类自己的成员
}                                                          // 结束：造题与算答案是同一次构造，答案存进 areaValue/periValue

Square::~Square()                                          // 派生类析构（override 已在头文件声明）
{                                                             // 函数体开始
}                                                          // 结束：基类虚析构保证 delete Graph* 时能调到这里

double Square::area() const      { return areaValue; }     // 覆盖纯虚函数：直接读父类缓存，不再现算
double Square::perimeter() const { return periValue; }     // 覆盖纯虚函数：直接读父类缓存
const char *Square::typeName() const { return "正方形"; }   // 覆盖纯虚函数：返回字符串字面量，无需动态内存
double Square::getSide() const   { return side; }          // 子类新增 getter：只读，故带 const

void Square::show() const                                  // 覆盖虚函数：在基类版本基础上补充边长
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 统一两位小数
    cout << "图形类型：正方形（边长 " << side << "）" << endl;  // 括号里的尺寸是基类写不出来的部分
    cout << "面积：" << area() << "   周长：" << perimeter() << endl;  // 调虚函数取答案，仍是动态联编
}                                                          // 结束：回看题目时调用

void Square::showParameters() const                        // 覆盖纯虚函数：答题前只给条件，绝不给答案
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 两位小数
    cout << "  它的边长是 " << side << " 。" << endl;        // 正方形只有一个尺寸
}                                                          // 结束：五个子类的这个方法格式各不相同，正是多态的体现

int Square::typeCode() const { return 0; }                 // 覆盖纯虚函数：文件中的类型码 0

void Square::saveData(ofstream &out) const                 // 覆盖纯虚函数：写出自己的参数
{                                                             // 函数体开始
    out << side;                                           // 只写 1 个数，题库不用知道写的是几个
}                                                          // 结束：类型码 + 各写各的，回答「如何同时保存基类和派生类对象」

void Square::loadData(ifstream &in)                        // 覆盖纯虚函数：读回参数并重建答案
{                                                             // 函数体开始
    in >> side;                                            // 读入边长
    areaValue = side * side;                               // 重算面积，写回继承来的基类成员
    periValue = 4.0 * side;                                // 重算周长
}                                                          // 结束：文件里不存答案，答案永远可由参数再算出来

Rectangle::Rectangle()                                     // 长方形默认构造
{                                                             // 函数体开始
    width = 0.0;                                           // 宽清零
    height = 0.0;                                          // 高清零
}                                                          // 结束：同样先自动调用 Graph()

Rectangle::Rectangle(double w, double h) : Graph(w * h, 2.0 * (w + h))  // 初始化列表传面积与周长给基类
{                                                             // 函数体开始
    width = w;                                             // 存宽
    height = h;                                            // 存高
}                                                          // 结束：与 Square 同一模式，体现代码复用的一致设计

Rectangle::~Rectangle()                                    // 派生类析构
{                                                             // 函数体开始
}                                                          // 结束

double Rectangle::area() const      { return areaValue; }  // 覆盖：读缓存面积
double Rectangle::perimeter() const { return periValue; }  // 覆盖：读缓存周长
const char *Rectangle::typeName() const { return "长方形"; }  // 覆盖：返回类型名
double Rectangle::getWidth() const  { return width; }      // 子类新增 getter：宽
double Rectangle::getHeight() const { return height; }     // 子类新增 getter：高

void Rectangle::show() const                               // 覆盖：显示宽与高
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 两位小数
    cout << "图形类型：长方形（宽 " << width << "，高 " << height << "）" << endl;  // 补充自己的尺寸
    cout << "面积：" << area() << "   周长：" << perimeter() << endl;  // 虚函数取答案
}                                                          // 结束

void Rectangle::showParameters() const                     // 覆盖：只给宽和高
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 两位小数
    cout << "  它的宽是 " << width << "，高是 " << height << " 。" << endl;  // 两个尺寸
}                                                          // 结束：格式与正方形不同，题库却无需判断类型

int Rectangle::typeCode() const { return 1; }              // 覆盖：类型码 1

void Rectangle::saveData(ofstream &out) const              // 覆盖：写出 2 个参数
{                                                             // 函数体开始
    out << width << " " << height;                         // 空格分隔，便于 loadData 用 >> 读回
}                                                          // 结束

void Rectangle::loadData(ifstream &in)                     // 覆盖：读回并重算
{                                                             // 函数体开始
    in >> width >> height;                                 // 读宽与高
    areaValue = width * height;                            // 重算面积
    periValue = 2.0 * (width + height);                    // 重算周长
}                                                          // 结束

Circle::Circle()                                           // 圆形默认构造
{                                                             // 函数体开始
    radius = 0.0;                                          // 半径清零
}                                                          // 结束

Circle::Circle(double r) : Graph(PI * r * r, 2.0 * PI * r)  // 初始化列表：把 πr² 与 2πr 传给基类
{                                                             // 函数体开始
    radius = r;                                            // 存半径
}                                                          // 结束

Circle::~Circle()                                          // 派生类析构
{                                                             // 函数体开始
}                                                          // 结束

double Circle::area() const      { return areaValue; }     // 覆盖：读缓存面积
double Circle::perimeter() const { return periValue; }     // 覆盖：读缓存周长
const char *Circle::typeName() const { return "圆形"; }     // 覆盖：返回类型名
double Circle::getRadius() const { return radius; }        // 子类新增 getter：半径

void Circle::show() const                                  // 覆盖：显示半径
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 两位小数
    cout << "图形类型：圆形（半径 " << radius << "）" << endl;  // 补充自己的尺寸
    cout << "面积：" << area() << "   周长：" << perimeter() << endl;  // 虚函数取答案
}                                                          // 结束

void Circle::showParameters() const                        // 覆盖：只给半径
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 两位小数
    cout << "  它的半径是 " << radius << " 。" << endl;      // 一个尺寸
}                                                          // 结束

int Circle::typeCode() const { return 2; }                 // 覆盖：类型码 2

void Circle::saveData(ofstream &out) const                 // 覆盖：写出 1 个参数
{                                                             // 函数体开始
    out << radius;                                         // 写半径
}                                                          // 结束

void Circle::loadData(ifstream &in)                        // 覆盖：读回并重算
{                                                             // 函数体开始
    in >> radius;                                          // 读半径
    areaValue = PI * radius * radius;                      // 重算面积
    periValue = 2.0 * PI * radius;                         // 重算周长
}                                                          // 结束

Triangle::Triangle()                                       // 三角形默认构造
{                                                             // 函数体开始
    sideA = 0.0;                                           // 边 A 清零
    sideB = 0.0;                                           // 边 B 清零
    sideC = 0.0;                                           // 边 C 清零
}                                                          // 结束

Triangle::Triangle(double a, double b, double c)           // 带参构造：因需先判合法，不能用初始化列表
{                                                             // 函数体开始
    sideA = a;                                             // 先存三条边
    sideB = b;                                             // 存边 B
    sideC = c;                                             // 存边 C

    if (!isValid())                                        // 三边关系不成立（两边之和不大于第三边）
    {                                                         // 分支/循环体开始
        areaValue = 0.0;                                   // 面积记 0，作为不合法标记
        periValue = 0.0;                                   // 周长记 0
        return;                                            // 提前返回，工厂会据此换一道合法题
    }                                                         // 分支/循环体结束

    double half = (sideA + sideB + sideC) / 2.0;           // 海伦公式的半周长 p
    areaValue = sqrt(half * (half - sideA) * (half - sideB) * (half - sideC));  // 海伦公式求面积
    periValue = sideA + sideB + sideC;                     // 周长为三边之和
}                                                          // 结束：五个子类里唯一的特例，答辩常被问到

Triangle::~Triangle()                                      // 派生类析构
{                                                             // 函数体开始
}                                                          // 结束

bool Triangle::isValid() const                             // 子类独有方法：三边合法性校验
{                                                             // 函数体开始
    if (sideA <= 0 || sideB <= 0 || sideC <= 0)            // 任一边非正
        return false;                                       // 不合法
    if (sideA + sideB <= sideC)                            // A+B 不大于 C
        return false;                                       // 不合法
    if (sideA + sideC <= sideB)                            // A+C 不大于 B
        return false;                                       // 不合法
    if (sideB + sideC <= sideA)                            // B+C 不大于 A
        return false;                                       // 不合法
    return true;                                            // 四条都通过，三边可构成三角形
}                                                          // 结束：防御式编程，避免随机三边算出无意义的面积

double Triangle::area() const      { return areaValue; }   // 覆盖：读缓存面积（海伦公式结果）
double Triangle::perimeter() const { return periValue; }   // 覆盖：读缓存周长
const char *Triangle::typeName() const { return "三角形"; } // 覆盖：返回类型名
double Triangle::getSideA() const { return sideA; }        // 子类新增 getter：边 A
double Triangle::getSideB() const { return sideB; }        // 子类新增 getter：边 B
double Triangle::getSideC() const { return sideC; }        // 子类新增 getter：边 C

void Triangle::show() const                                // 覆盖：显示三条边
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 两位小数
    cout << "图形类型：三角形（三边 " << sideA << "、" << sideB   // 第一行：打印类型与前两条边
         << "、" << sideC << "）" << endl;                  // 续行：打印第三条边并换行
    cout << "面积：" << area() << "   周长：" << perimeter() << endl;  // 虚函数取答案
}                                                          // 结束：跨行语句中间插行尾注释是合法的

void Triangle::showParameters() const                      // 覆盖：只给三条边
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 两位小数
    cout << "  它的三条边分别是 " << sideA << "、" << sideB   // 第一行：前两条边
         << "、" << sideC << " 。" << endl;                 // 续行：第三条边
}                                                          // 结束

int Triangle::typeCode() const { return 3; }               // 覆盖：类型码 3

void Triangle::saveData(ofstream &out) const               // 覆盖：写出 3 个参数
{                                                             // 函数体开始
    out << sideA << " " << sideB << " " << sideC;          // 三条边空格分隔
}                                                          // 结束

void Triangle::loadData(ifstream &in)                      // 覆盖：读回三边、校验并重算
{                                                             // 函数体开始
    in >> sideA >> sideB >> sideC;                         // 读三条边

    if (!isValid())                                        // 文件数据可能损坏，仍要校验
    {                                                         // 分支/循环体开始
        areaValue = 0.0;                                   // 面积记 0
        periValue = 0.0;                                   // 周长记 0
        return;                                            // 提前返回
    }                                                         // 分支/循环体结束

    double half = (sideA + sideB + sideC) / 2.0;           // 半周长
    areaValue = sqrt(half * (half - sideA) * (half - sideB) * (half - sideC));  // 海伦公式重算面积
    periValue = sideA + sideB + sideC;                     // 重算周长
}                                                          // 结束：与构造函数逻辑一致，保证答案与参数同步

Trapezoid::Trapezoid()                                     // 梯形默认构造
{                                                             // 函数体开始
    upper = 0.0;                                           // 上底清零
    lower = 0.0;                                           // 下底清零
    height = 0.0;                                          // 高清零
    left = 0.0;                                            // 左腰清零
    right = 0.0;                                           // 右腰清零
}                                                          // 结束

Trapezoid::Trapezoid(double u, double l, double h, double le, double ri)  // 带参构造：参数最多
    : Graph((u + l) * h / 2.0, u + l + le + ri)           // 初始化列表：把面积与周长一次算好交给基类
{                                                             // 函数体开始
    upper = u;                                             // 存上底
    lower = l;                                             // 存下底
    height = h;                                            // 存高
    left = le;                                             // 存左腰
    right = ri;                                            // 存右腰
}                                                          // 结束：仍是同一套「初始化列表调基类构造」模式

Trapezoid::~Trapezoid()                                    // 派生类析构
{                                                             // 函数体开始
}                                                          // 结束

double Trapezoid::area() const      { return areaValue; }  // 覆盖：读缓存面积
double Trapezoid::perimeter() const { return periValue; }  // 覆盖：读缓存周长
const char *Trapezoid::typeName() const { return "梯形"; }  // 覆盖：返回类型名
double Trapezoid::getUpper() const  { return upper; }      // 子类新增 getter：上底
double Trapezoid::getLower() const  { return lower; }      // 子类新增 getter：下底
double Trapezoid::getHeight() const { return height; }     // 子类新增 getter：高

void Trapezoid::show() const                               // 覆盖：显示五个尺寸
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 两位小数
    cout << "图形类型：梯形（上底 " << upper << "，下底 " << lower   // 第一行：上下底
         << "，高 " << height << "，腰 " << left << "、" << right << "）" << endl;  // 续行：高与两腰
    cout << "面积：" << area() << "   周长：" << perimeter() << endl;  // 虚函数取答案
}                                                          // 结束

void Trapezoid::showParameters() const                     // 覆盖：只给五个尺寸
{                                                             // 函数体开始
    cout << fixed << setprecision(2);                      // 两位小数
    cout << "  它的上底是 " << upper << "，下底是 " << lower   // 第一行：上下底
         << "，高是 " << height << "，两条腰分别是 " << left    // 续行：高与左腰
         << " 和 " << right << " 。" << endl;               // 续行：右腰
}                                                          // 结束：五种子类参数个数都不同，全靠各自实现

int Trapezoid::typeCode() const { return 4; }              // 覆盖：类型码 4

void Trapezoid::saveData(ofstream &out) const              // 覆盖：写出 5 个参数
{                                                             // 函数体开始
    out << upper << " " << lower << " " << height << " " << left << " " << right;  // 五个尺寸空格分隔
}                                                          // 结束：正方形写 1 个数、梯形写 5 个数，题库一视同仁

void Trapezoid::loadData(ifstream &in)                     // 覆盖：读回 5 个参数并重算
{                                                             // 函数体开始
    in >> upper >> lower >> height >> left >> right;       // 读五个尺寸
    areaValue = (upper + lower) * height / 2.0;            // 重算面积
    periValue = upper + lower + left + right;              // 重算周长
}                                                          // 结束：全部序列化逻辑结束
