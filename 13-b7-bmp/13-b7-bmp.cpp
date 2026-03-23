/* 班级 学号 姓名 */
#include <iostream>
#include <iomanip>  //用于debug信息打印时的格式
#include <fstream>
//不再允许加入任何头文件，特别是<Windows.h>/<Wingdi.h>，查到就是0分甚至是倒扣-20 ！！！
using namespace std;

#include "13-b7-bmp.h"

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：is_debug，用于查看调试信息，不需要实现（或者按自己的方式实现，对debug的输出不做要求）
            其余内容按需补充
***************************************************************************/
bitmap::bitmap(const char* const filename, const bool is_debug)
    : is_debug(is_debug)
{
    ifstream in;
    in.open(filename, ios::in | ios::binary);
    if (!in.is_open())
    {
        cout << "文件打开失败" << endl;
        return;
    }
    in.read((char*)&fileheader, sizeof(BITMAP_FILE_HEADER));
    cout << (in.gcount() == sizeof(BITMAP_FILE_HEADER)) << endl;
    if (in.gcount() != sizeof(BITMAP_FILE_HEADER))
    {
        cout << "读取失败" << endl;
        return;
    }
    if (fileheader.bfType != 0x4D42)
    {
        cout << "文件类型不符合" << endl;
        in.close();
        return;
    }
    in.read((char*)&infoheader, sizeof(BITMAP_INFO_HEADER));
    cout << (in.gcount() == sizeof(BITMAP_INFO_HEADER)) * 2 << endl;
    if (in.gcount() != sizeof(BITMAP_INFO_HEADER))
    {
        cout << "读取失败" << endl;
        return;
    }
    if (infoheader.biBitCount <= 8)
    {
        cout << "bitcount:" << infoheader.biBitCount << endl;
        int palettesize = (infoheader.biBitCount == 1) ? 2 :
            (infoheader.biBitCount == 4) ? 16 :
            (infoheader.biBitCount == 8) ? 256 : 0;
        Color = new char[palettesize * 4];
        if (Color == NULL)
        {
            cout << "申请内存失败" << endl;
            return;
        }
        in.read(Color, palettesize * 4);
        if (in.gcount() != palettesize * 4)
        {
            cout << "读取失败" << endl;
            return;
        }
    }
    else
    {
        Color = NULL;
    }
    Image = new char[infoheader.biSizeImage];
    if (Image == NULL)
    {
        cout << "申请失败" << endl;
        return;
    }
    in.read(Image, infoheader.biSizeImage);
    if (in.gcount() != infoheader.biSizeImage)
    {
        cout << "读取失败" << endl;
        return;
    }
    else
    {
        cout << "读入成功！" << endl;
    }
    in.close();
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：按需补充
***************************************************************************/
bitmap::~bitmap()
{
    if (Color != NULL)
        delete[]Color;
    delete[]Image;
    
}

//按需增加内容
int bitmap::show(const int top_left_x, const int top_left_y, const int angle, const bool is_mirror,
    void (*draw_point)(const int x, const int y, const unsigned char red, const unsigned char green, const unsigned char blue)) const
{
    if (is_mirror == 0)
    {
        if (angle == 0)
        {
            if (infoheader.biBitCount == 1)
            {
                int hangzongzijie = infoheader.biWidth / 8 + (infoheader.biWidth % 8 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= 0; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= infoheader.biWidth % 8 == 0 ? 0 : 8 - infoheader.biWidth % 8; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 4)
            {
                int hangzongzijie = infoheader.biWidth / 2 + (infoheader.biWidth % 2 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= 0; i -= 4)
                        {
                            unsigned int bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= infoheader.biWidth % 2 == 0 ? 0 : 4; i--)
                        {
                            char bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 8)
            {
                int hangzongzijie = infoheader.biWidth;
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        unsigned char bit = reading;
                        RGB_r r;
                        r.RGB_B = *(Color + 4 * bit);
                        r.RGB_G = *(Color + 4 * bit + 1);
                        r.RGB_R = *(Color + 4 * bit + 2);
                        draw_point(top_left_x + width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 24)
            {
                int hangzongzijie = infoheader.biWidth * 3;
                int tianchonghou = (infoheader.biWidth * 3 / 4 + (infoheader.biWidth * 3 % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        draw_point(top_left_x + width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 32)
            {
                int hangzongzijie = infoheader.biWidth * 4;
                int tianchonghou = hangzongzijie;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    unsigned char bg_red = 0, bg_green = 0, bg_blue = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 3);
                        unsigned char alpha = (reading) & 0xFF;
                        draw_point(top_left_x + width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);

                        width++;

                    }
                }

            }
        }
        if (angle == 90)
        {
            if (infoheader.biBitCount == 1)
            {
                int hangzongzijie = infoheader.biWidth / 8 + (infoheader.biWidth % 8 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= 0; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biHeight - n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= infoheader.biWidth % 8 == 0 ? 0 : 8 - infoheader.biWidth % 8; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biHeight - n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 4)
            {
                int hangzongzijie = infoheader.biWidth / 2 + (infoheader.biWidth % 2 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= 0; i -= 4)
                        {
                            unsigned int bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biHeight - n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= infoheader.biWidth % 2 == 0 ? 0 : 4; i--)
                        {
                            char bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biHeight - n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 8)
            {
                int hangzongzijie = infoheader.biWidth;
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        unsigned char bit = reading;
                        RGB_r r;
                        r.RGB_B = *(Color + 4 * bit);
                        r.RGB_G = *(Color + 4 * bit + 1);
                        r.RGB_R = *(Color + 4 * bit + 2);
                        draw_point(top_left_x + infoheader.biHeight - n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 24)
            {
                int hangzongzijie = infoheader.biWidth * 3;
                int tianchonghou = (infoheader.biWidth * 3 / 4 + (infoheader.biWidth * 3 % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        draw_point(top_left_x + infoheader.biHeight - n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 32)
            {
                int hangzongzijie = infoheader.biWidth * 4;
                int tianchonghou = hangzongzijie;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    unsigned char bg_red = 0, bg_green = 0, bg_blue = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 3);
                        unsigned char alpha = (reading) & 0xFF;
                        draw_point(top_left_x + infoheader.biHeight - n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);

                        width++;

                    }
                }

            }
        }
        if (angle == 180)
        {
            if (infoheader.biBitCount == 1)
            {
                int hangzongzijie = infoheader.biWidth / 8 + (infoheader.biWidth % 8 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= 0; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biWidth - width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= infoheader.biWidth % 8 == 0 ? 0 : 8 - infoheader.biWidth % 8; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biWidth - width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 4)
            {
                int hangzongzijie = infoheader.biWidth / 2 + (infoheader.biWidth % 2 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= 0; i -= 4)
                        {
                            unsigned int bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biWidth - width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= infoheader.biWidth % 2 == 0 ? 0 : 4; i--)
                        {
                            char bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biWidth - width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 8)
            {
                int hangzongzijie = infoheader.biWidth;
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        unsigned char bit = reading;
                        RGB_r r;
                        r.RGB_B = *(Color + 4 * bit);
                        r.RGB_G = *(Color + 4 * bit + 1);
                        r.RGB_R = *(Color + 4 * bit + 2);
                        draw_point(top_left_x + infoheader.biWidth - width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 24)
            {
                int hangzongzijie = infoheader.biWidth * 3;
                int tianchonghou = (infoheader.biWidth * 3 / 4 + (infoheader.biWidth * 3 % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        draw_point(top_left_x + infoheader.biWidth - width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 32)
            {
                int hangzongzijie = infoheader.biWidth * 4;
                int tianchonghou = hangzongzijie;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    unsigned char bg_red = 0, bg_green = 0, bg_blue = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 3);
                        unsigned char alpha = (reading) & 0xFF;
                        draw_point(top_left_x + infoheader.biWidth - width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);

                        width++;

                    }
                }

            }
        }
        if (angle == 270)
        {
            if (infoheader.biBitCount == 1)
            {
                int hangzongzijie = infoheader.biWidth / 8 + (infoheader.biWidth % 8 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= 0; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + +n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= infoheader.biWidth % 8 == 0 ? 0 : 8 - infoheader.biWidth % 8; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + +n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 4)
            {
                int hangzongzijie = infoheader.biWidth / 2 + (infoheader.biWidth % 2 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= 0; i -= 4)
                        {
                            unsigned int bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + +n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= infoheader.biWidth % 2 == 0 ? 0 : 4; i--)
                        {
                            char bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + +n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 8)
            {
                int hangzongzijie = infoheader.biWidth;
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        unsigned char bit = reading;
                        RGB_r r;
                        r.RGB_B = *(Color + 4 * bit);
                        r.RGB_G = *(Color + 4 * bit + 1);
                        r.RGB_R = *(Color + 4 * bit + 2);
                        draw_point(top_left_x + +n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 24)
            {
                int hangzongzijie = infoheader.biWidth * 3;
                int tianchonghou = (infoheader.biWidth * 3 / 4 + (infoheader.biWidth * 3 % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        draw_point(top_left_x + +n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 32)
            {
                int hangzongzijie = infoheader.biWidth * 4;
                int tianchonghou = hangzongzijie;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    unsigned char bg_red = 0, bg_green = 0, bg_blue = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 3);
                        unsigned char alpha = (reading) & 0xFF;
                        draw_point(top_left_x + +n, top_left_y + width, r.RGB_R, r.RGB_G, r.RGB_B);

                        width++;

                    }
                }

            }
        }
    }
    if (is_mirror == 1)
    {
        if (angle == 0)
        {
            if (infoheader.biBitCount == 1)
            {
                int hangzongzijie = infoheader.biWidth / 8 + (infoheader.biWidth % 8 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= 0; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biWidth -width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= infoheader.biWidth % 8 == 0 ? 0 : 8 - infoheader.biWidth % 8; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biWidth - width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 4)
            {
                int hangzongzijie = infoheader.biWidth / 2 + (infoheader.biWidth % 2 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= 0; i -= 4)
                        {
                            unsigned int bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biWidth - width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= infoheader.biWidth % 2 == 0 ? 0 : 4; i--)
                        {
                            char bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biWidth - width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 8)
            {
                int hangzongzijie = infoheader.biWidth;
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        unsigned char bit = reading;
                        RGB_r r;
                        r.RGB_B = *(Color + 4 * bit);
                        r.RGB_G = *(Color + 4 * bit + 1);
                        r.RGB_R = *(Color + 4 * bit + 2);
                        draw_point(top_left_x + infoheader.biWidth - width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 24)
            {
                int hangzongzijie = infoheader.biWidth * 3;
                int tianchonghou = (infoheader.biWidth * 3 / 4 + (infoheader.biWidth * 3 % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        draw_point(top_left_x + infoheader.biWidth - width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 32)
            {
                int hangzongzijie = infoheader.biWidth * 4;
                int tianchonghou = hangzongzijie;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    unsigned char bg_red = 0, bg_green = 0, bg_blue = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 3);
                        unsigned char alpha = (reading) & 0xFF;
                        draw_point(top_left_x + infoheader.biWidth - width, top_left_y + n, r.RGB_R, r.RGB_G, r.RGB_B);

                        width++;

                    }
                }

            }
        }
        if (angle == 90)
        {
            if (infoheader.biBitCount == 1)
            {
                int hangzongzijie = infoheader.biWidth / 8 + (infoheader.biWidth % 8 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= 0; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biHeight - n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= infoheader.biWidth % 8 == 0 ? 0 : 8 - infoheader.biWidth % 8; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biHeight - n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 4)
            {
                int hangzongzijie = infoheader.biWidth / 2 + (infoheader.biWidth % 2 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= 0; i -= 4)
                        {
                            unsigned int bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biHeight - n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= infoheader.biWidth % 2 == 0 ? 0 : 4; i--)
                        {
                            char bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + infoheader.biHeight - n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 8)
            {
                int hangzongzijie = infoheader.biWidth;
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        unsigned char bit = reading;
                        RGB_r r;
                        r.RGB_B = *(Color + 4 * bit);
                        r.RGB_G = *(Color + 4 * bit + 1);
                        r.RGB_R = *(Color + 4 * bit + 2);
                        draw_point(top_left_x + infoheader.biHeight - n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 24)
            {
                int hangzongzijie = infoheader.biWidth * 3;
                int tianchonghou = (infoheader.biWidth * 3 / 4 + (infoheader.biWidth * 3 % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        draw_point(top_left_x + infoheader.biHeight - n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 32)
            {
                int hangzongzijie = infoheader.biWidth * 4;
                int tianchonghou = hangzongzijie;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    unsigned char bg_red = 0, bg_green = 0, bg_blue = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 3);
                        unsigned char alpha = (reading) & 0xFF;
                        draw_point(top_left_x + infoheader.biHeight - n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);

                        width++;

                    }
                }

            }
        }
        if (angle == 180)
        {
            if (infoheader.biBitCount == 1)
            {
                int hangzongzijie = infoheader.biWidth / 8 + (infoheader.biWidth % 8 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= 0; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= infoheader.biWidth % 8 == 0 ? 0 : 8 - infoheader.biWidth % 8; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 4)
            {
                int hangzongzijie = infoheader.biWidth / 2 + (infoheader.biWidth % 2 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= 0; i -= 4)
                        {
                            unsigned int bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= infoheader.biWidth % 2 == 0 ? 0 : 4; i--)
                        {
                            char bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 8)
            {
                int hangzongzijie = infoheader.biWidth;
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        unsigned char bit = reading;
                        RGB_r r;
                        r.RGB_B = *(Color + 4 * bit);
                        r.RGB_G = *(Color + 4 * bit + 1);
                        r.RGB_R = *(Color + 4 * bit + 2);
                        draw_point(top_left_x + width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 24)
            {
                int hangzongzijie = infoheader.biWidth * 3;
                int tianchonghou = (infoheader.biWidth * 3 / 4 + (infoheader.biWidth * 3 % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        draw_point(top_left_x + width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 32)
            {
                int hangzongzijie = infoheader.biWidth * 4;
                int tianchonghou = hangzongzijie;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    unsigned char bg_red = 0, bg_green = 0, bg_blue = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 3);
                        unsigned char alpha = (reading) & 0xFF;
                        draw_point(top_left_x + width, top_left_y + infoheader.biHeight - n, r.RGB_R, r.RGB_G, r.RGB_B);

                        width++;

                    }
                }

            }
        }
        if (angle == 270)
        {
            if (infoheader.biBitCount == 1)
            {
                int hangzongzijie = infoheader.biWidth / 8 + (infoheader.biWidth % 8 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= 0; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x +n, top_left_y + infoheader.biWidth-width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 7; i >= infoheader.biWidth % 8 == 0 ? 0 : 8 - infoheader.biWidth % 8; i--)
                        {
                            char bit = (reading >> i) & 1;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 4)
            {
                int hangzongzijie = infoheader.biWidth / 2 + (infoheader.biWidth % 2 == 0 ? 0 : 1);
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie - 1; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= 0; i -= 4)
                        {
                            unsigned int bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;
                        }
                    }
                    for (int m = hangzongzijie - 1; m < hangzongzijie; m++)
                    {
                        char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        for (int i = 4; i >= infoheader.biWidth % 2 == 0 ? 0 : 4; i--)
                        {
                            char bit = (reading >> i) & 0xF;
                            RGB_r r;
                            r.RGB_B = *(Color + 4 * bit);
                            r.RGB_G = *(Color + 4 * bit + 1);
                            r.RGB_R = *(Color + 4 * bit + 2);
                            draw_point(top_left_x + n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);
                            width++;

                        }
                    }
                }

            }
            if (infoheader.biBitCount == 8)
            {
                int hangzongzijie = infoheader.biWidth;
                int tianchonghou = (hangzongzijie / 4 + (hangzongzijie % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < hangzongzijie; m++)
                    {
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m);
                        unsigned char bit = reading;
                        RGB_r r;
                        r.RGB_B = *(Color + 4 * bit);
                        r.RGB_G = *(Color + 4 * bit + 1);
                        r.RGB_R = *(Color + 4 * bit + 2);
                        draw_point(top_left_x + n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 24)
            {
                int hangzongzijie = infoheader.biWidth * 3;
                int tianchonghou = (infoheader.biWidth * 3 / 4 + (infoheader.biWidth * 3 % 4 == 0 ? 0 : 1)) * 4;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 3 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        draw_point(top_left_x + n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);
                        width++;

                    }
                }

            }
            if (infoheader.biBitCount == 32)
            {
                int hangzongzijie = infoheader.biWidth * 4;
                int tianchonghou = hangzongzijie;
                for (int n = infoheader.biHeight; n > 0; n--)
                {
                    int width = 0;
                    unsigned char bg_red = 0, bg_green = 0, bg_blue = 0;
                    for (int m = 0; m < infoheader.biWidth; m++)
                    {
                        RGB_r r;
                        unsigned char reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4);
                        r.RGB_B = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 1);
                        r.RGB_G = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 2);
                        r.RGB_R = (reading) & 0xFF;
                        reading = *(Image + tianchonghou * (infoheader.biHeight - n) + m * 4 + 3);
                        unsigned char alpha = (reading) & 0xFF;
                        draw_point(top_left_x + n, top_left_y + infoheader.biWidth - width, r.RGB_R, r.RGB_G, r.RGB_B);

                        width++;

                    }
                }

            }
        }
    }
    return 0;
}
