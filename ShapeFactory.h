#ifndef SHAPEFACTORY_H                                     // 头文件守卫：防止重复包含
#define SHAPEFACTORY_H                                     // 定义守卫宏

#include "Graph.h"                                        // 工厂返回的是 Graph*，必须知道抽象基类声明

class ShapeFactory                                        // 简单工厂类：把「new 具体子类」这件事收敛到唯一出口
{                                                             // 类体开始
public:                                                    // 全部公有：题库只调用它，不需要继承
    ShapeFactory();                                        // 默认构造
    ~ShapeFactory();                                       // 析构（非虚即可，本类不被继承）

    double randDouble(double low, double high);            // 生成区间内保留一位小数的随机尺寸
    Graph *createByKind(int kind);                         // 按编号 0-4 创建带随机尺寸的具体图形
    Graph *createRandomShape();                            // 随机出题：选类型 + 合法性兜底，返回基类指针
    Graph *createByTypeCode(int code);                     // 按类型码创建空壳对象，供文件恢复时填参数
};                                                         // ShapeFactory 类定义结束

#endif                                                     // 结束头文件守卫
