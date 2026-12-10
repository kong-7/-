#ifndef USERMANAGER_H                                      // 头文件守卫：防止重复包含
#define USERMANAGER_H                                      // 定义守卫宏

#include <string>                                          // string：用户名、密码、文件名
#include <vector>                                          // vector：保存全部用户档案
using namespace std;                                       // 引入标准命名空间

struct User                                               // 用户档案结构体：纯数据，用 struct 表示成员默认公有
{                                                             // 类体开始
    string name;                                           // 用户名
    string password;                                       // 密码（课程作业中明文保存，不涉及真实安全要求）
    int    totalScore;                                     // 累计得分（每个得分点 5 分）
    int    totalQuestions;                                 // 累计做题数（用于计算正确率与平均用时）
    int    totalSeconds;                                   // 累计答题用时（秒）

    User()                                                 // 默认构造：把三个统计值清零
    {                                                         // 函数体开始
        totalScore = 0;                                    // 初始得分 0
        totalQuestions = 0;                                // 初始题数 0
        totalSeconds = 0;                                  // 初始用时 0
    }                                                      // 默认构造结束

    User(const string &n, const string &p, int s, int q, int sec)  // 带参构造：从文件读档时一次性填入
    {                                                         // 函数体开始
        name = n;                                          // 用户名
        password = p;                                      // 密码
        totalScore = s;                                    // 累计得分
        totalQuestions = q;                                // 累计题数
        totalSeconds = sec;                                // 累计用时
    }                                                      // 带参构造结束：重载构造，与默认构造成对
};                                                         // User 结构体定义结束

class UserManager                                          // 用户管理类：注册、登录、注销、统计与排行榜
{                                                             // 类体开始
private:                                                   // 私有成员：登录状态对外只读（封装）
    vector<User> users;                                    // 存对象而非指针：User 不需要多态，值语义即可
    User         current;                                  // 当前登录用户的档案副本
    bool         loggedIn;                                 // 登录标志：主程序的门禁就靠它
    string       fileName;                                 // 用户档案文件名

    int    findUser(const string &name) const;             // 按用户名查找下标，找不到返回 -1
    bool   loadUsers();                                    // 从文件读入全部用户
    bool   saveUsers() const;                              // 把全部用户写回文件

    double accuracyOf(const User &u) const;                // 正确率（百分比）
    double avgSecondsOf(const User &u) const;              // 平均每题用时（秒）
    void   sortByAccuracy(vector<User> &rank) const;       // 按正确率降序排序（冒泡）
    void   sortBySpeed(vector<User> &rank) const;          // 按平均用时升序排序（冒泡）

public:                                                    // 公有接口
    UserManager(const char *file);                         // 构造：记录文件名、置未登录、自动读档

    bool   registerUser(const string &name, const string &password);  // 注册：校验重名后写文件
    bool   login(const string &name, const string &password);         // 登录：校验密码，成功则置 loggedIn=true
    void   logout();                                       // 注销：把 loggedIn 置 false，门禁重新生效
    bool   isLoggedIn() const;                             // 查询登录状态（门禁判断依据）
    string currentName() const;                            // 返回当前用户名，未登录时返回「游客」

    void   addPractice(int questions, int score, int seconds);  // 累加一次练习的题数、得分、用时
    void   showRanking() const;                            // 两个榜：正确率榜、答题速度榜
    void   showMyStats() const;                            // 当前用户的成绩与两项排名
};                                                         // UserManager 类定义结束

#endif                                                     // 结束头文件守卫
