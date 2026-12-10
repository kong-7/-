#define _CRT_SECURE_NO_WARNINGS                            // 关闭 MSVC 的 C4996 警告

#include "ShapeFactory.h"                                 // 包含本类声明
#include "Shapes.h"                                       // 只有工厂认识五个具体子类，题库不认识（依赖倒置的关键）
#include <cstdlib>                                        // rand() 所在头文件
using namespace std;                                       // 引入标准命名空间

ShapeFactory::ShapeFactory()                               // 默认构造实现
{                                                             // 函数体开始
}                                                          // 构造结束：工厂无状态，不需要初始化成员

ShapeFactory::~ShapeFactory()                              // 析构实现
{                                                             // 函数体开始
}                                                          // 析构结束：工厂不拥有已创建的对象，所有权交给题库

double ShapeFactory::randDouble(double low, double high)  // 生成 [low, high] 内一位小数的随机尺寸
{                                                             // 分支/循环体开始
    int step = (int)((high - low) * 10);                   // 把区间放大 10 倍，转成整数步数
    int r = rand() % (step + 1);                          // 取 0 到 step 之间的随机整数
    return low + r / 10.0;                                // 除回 10，得到保留一位小数的尺寸
}                                                          // 结束：尺寸全部随机产生，用户从不输入尺寸

Graph *ShapeFactory::createByKind(int kind)                // 按编号创建具体图形，返回统一的 Graph*
{                                                             // 函数体开始
    if (kind == 0)                                         // 编号 0：正方形
        return new Square(randDouble(1, 10));              // new 出派生对象，边长随机 1.0-10.0
    else if (kind == 1)                                   // 编号 1：长方形
        return new Rectangle(randDouble(1, 10), randDouble(1, 10));  // 宽、高各随机 1.0-10.0
    else if (kind == 2)                                   // 编号 2：圆形
        return new Circle(randDouble(1, 10));              // 半径随机 1.0-10.0
    else if (kind == 3)                                   // 编号 3：三角形
        return new Triangle(randDouble(3, 10), randDouble(3, 10), randDouble(3, 10));  // 三边各随机 3.0-10.0
    else                                                   // 其他编号一律按梯形处理，保证必有一个对象返回
        return new Trapezoid(randDouble(2, 8), randDouble(9, 15),   // 上底 2-8、下底 9-15
                             randDouble(2, 8), randDouble(2, 8), randDouble(2, 8));  // 高与两腰 2-8
}                                                          // 结束：全项目唯一出现 new Square/Circle 等具体类名的地方

Graph *ShapeFactory::createRandomShape()                   // 随机出一道题，供 QuestionBank::makeQuestion 调用
{                                                             // 函数体开始
    Graph *p = createByKind(rand() % 5);                   // rand()%5 等概率选中 0-4，返回基类指针

    if (p->area() <= 0 || p->perimeter() <= 0)             // 用虚函数检查数值是否合法（主要是三边不成立的三角形）
    {                                                         // 分支/循环体开始
        delete p;                                          // 先释放不合法对象，避免内存泄漏
        p = new Triangle(6, 8, 10);                        // 换成固定的直角三角形 6-8-10 作为兜底
    }                                                         // 分支/循环体结束

    return p;                                              // 把基类指针交给题库，题库无需知道具体类型
}                                                          // 结束：合法性判断也靠虚函数，工厂里没有按类型写的 if

Graph *ShapeFactory::createByTypeCode(int code)            // 按文件中的类型码创建一个「空壳」图形对象
{                                                             // 函数体开始
    if (code == 0)                                         // 类型码 0：正方形
        return new Square();                               // 调默认构造，尺寸先为 0
    else if (code == 1)                                   // 类型码 1：长方形
        return new Rectangle();                            // 调默认构造
    else if (code == 2)                                   // 类型码 2：圆形
        return new Circle();                               // 调默认构造
    else if (code == 3)                                   // 类型码 3：三角形
        return new Triangle();                             // 调默认构造
    else                                                   // 其他类型码一律按梯形处理
        return new Trapezoid();                            // 调默认构造
}                                                          // 结束：造空壳后由 loadData() 虚函数填参数并重算答案
