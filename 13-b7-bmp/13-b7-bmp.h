/* 班级 学号 姓名 */
#pragma once

//不允许加入任何头文件，特别是<Windows.h>/<Wingdi.h>，查到就是0分甚至是倒扣-20 ！！！

//关于BMP的微软官方文档：
// https://learn.microsoft.com/zh-cn/windows/win32/api/wingdi/ns-wingdi-bitmap

//自行查阅相关资料，了解下面这几个预编译命令的作用，看能否给你的作业带来方便！！！
//#pragma pack(show) //以警告信息的形式显示当前字节对齐的值
//#pragma pack(push) //将当前字节对齐值压入编译器栈的栈顶
//#pragma pack(push, 4) //将当前字节对齐值压入编译器栈的栈顶，然后再将4设置当前值
//#pragma pack(pop)  //将编译器栈栈顶的字节对齐值弹出并设置为当前值
//#pragma pack() //不带参数是恢复默认值

//允许定义其它需要的结构体（类）、常量、常变量等
#pragma pack(push,1)
struct BITMAP_FILE_HEADER
{
    short bfType;
    int bfSize;
    short bfReserved1;
    short bfReserved2;
    int bfOffBits;
};
struct BITMAP_INFO_HEADER
{
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
};
struct RGB_r
{
    unsigned char RGB_B;
    unsigned char RGB_G;
    unsigned char RGB_R;
};
#pragma pack(pop)
class bitmap {
private:
    const bool is_debug;
    /* 自行添加你需要的数据成员及成员函数，不限制数量 */
    BITMAP_FILE_HEADER fileheader;
    BITMAP_INFO_HEADER infoheader;
    char* Color;
    char* Image;
public:
    /* 公有部分不允许添加任何内容 */
    bitmap(const char *const filename, const bool is_debug);
    ~bitmap();
    int show(const int top_left_x, const int top_left_y, const int angle, const bool is_mirror, 
                void (*draw_point)(const int x, const int y, const unsigned char red, const unsigned char green, const unsigned char blue)) const;
};
