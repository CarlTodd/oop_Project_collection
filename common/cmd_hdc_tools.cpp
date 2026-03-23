/*计科 秦姝玥 2453172*/

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <Windows.h>
#include "../include/cmd_hdc_tools.h"
#include<cmath>
using namespace std;

#if !HDC_SERIES_BY_TEACHER	//未定义的情况下才打开条件编译

/* 允许添加需要的头文件 */

extern "C" WINBASEAPI HWND WINAPI GetConsoleWindow(); //VS中此处会有波浪线，不影响正常使用

/* 已定义的静态全局变量 */
static HWND hWnd = GetConsoleWindow();
static HDC hdc = NULL;
static const double PI = 3.14159;
static int _BgColor_, _FgColor_, _Width_, _High;
static int _Delay_ms;

/* 允许适度使用静态全局变量，但仅限static，即外部不可见 */

/* 此处允许添加自定义函数，但仅限static，即外部不可见 */

/* 下面给出了几个基本函数的完整实现，不要改动 */
/***************************************************************************
  函数名称：
  功    能：初始化
  输入参数：const int bgcolor：背景色
            const int fgcolor：前景色
			const int width  ：屏幕宽度（点阵）
			const int high   ：屏幕高度（点阵）
  返 回 值：
  说    明：
***************************************************************************/
void hdc_init(const int bgcolor, const int fgcolor, const int width, const int high)
{
	/* 先释放，防止不release而再次init（hdc_release可重入） */
	hdc_release();

	/* 窗口init后，用一个静态全局量记录，后续hdc_cls()会用到 */
	_BgColor_ = bgcolor;
	_FgColor_ = fgcolor;
	_Width_ = width;
	_High = high;

	hdc = GetDC(hWnd);

	cct_setcursor(CCT_CURSOR_INVISIBLE);
	cct_setcolor(bgcolor, fgcolor);
	cct_setfontsize("点阵字体", 16);
	cct_setconsoleborder(width / 8 + !!(width % 8), high / 16 + !!(high % 16)); //将点阵的宽度及高度转换为特定字体的行列数，!!的含义：如果不是8/16的倍数，行列多+1
	cct_cls();
}

/***************************************************************************
  函数名称：
  功    能：释放画图资源
  输入参数：
  返 回 值：
  说    明：可重入
***************************************************************************/
void hdc_release()
{
	if (hdc) {
		ReleaseDC(hWnd, hdc);
		hdc = NULL;
		cct_setcursor(CCT_CURSOR_VISIBLE_NORMAL);
	}
}

/***************************************************************************
  函数名称：
  功    能：设置延时
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void hdc_set_delay(int ms)
{
	if (ms > 0)
		_Delay_ms = ms;
	else
		_Delay_ms = 0;
}

/***************************************************************************
  函数名称：
  功    能：设置画笔颜色，传入RGB值
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void hdc_set_pencolor(const int RGB_value)
{
	SelectObject(hdc, GetStockObject(DC_PEN));
	SetDCPenColor(hdc, RGB_value);
}

/***************************************************************************
  函数名称：
  功    能：设置画笔颜色，传入RGB三色，值0-255
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void hdc_set_pencolor(const unsigned char red, const unsigned char green, const unsigned char blue)
{
	hdc_set_pencolor(RGB(red, green, blue));
}

/***************************************************************************
  函数名称：
  功    能：清除屏幕上现有的图形
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void hdc_cls()
{
    /* 发现一定要换一种颜色初始化才能清除像素点，找到更简便方法的同学可以通知我 */
	hdc_init(_BgColor_, (_FgColor_  + 1) % 16, _Width_, _High);

	hdc_init(_BgColor_, _FgColor_, _Width_, _High);

	/* 部分机器上运行demo时，会出现hdc_cls()后第一根线有缺线的情况，加延时即可
	   如果部分机器运行还有问题，调高此延时值 */
	Sleep(30);
}

/***************************************************************************
  函数名称：
  功    能：在(x,y)位置处用指定颜色画出一个像素点
  输入参数：const int x：x坐标，左上角为(0,0)
            const int y：y坐标，左上角为(0,0)
  返 回 值：
  说    明：颜色直接用当前设定，可以在调用处指定
***************************************************************************/
static inline void hdc_base_point(const int x, const int y)
{
	MoveToEx(hdc, x - 1, y - 1, NULL);
	LineTo(hdc, x, y);
	if (_Delay_ms > 0)
		Sleep(_Delay_ms);
}

/***************************************************************************
  函数名称：
  功    能：在(x1,y1)-(x2,y2)之间画出一个像素点的连线
  输入参数：const int x1：起点x坐标，左上角为(0,0)
			const int y1：起点y坐标，左上角为(0,0)
			const int x2：终点y坐标，左上角为(0,0)
			const int y2：终点y坐标，左上角为(0,0)
  返 回 值：
  说    明：颜色直接用当前设定
***************************************************************************/
static inline void hdc_base_line(const int x1, const int y1, const int x2, const int y2)
{
	MoveToEx(hdc, x1, y1, NULL);
	LineTo(hdc, x2, y2);
	if (_Delay_ms > 0)
		Sleep(_Delay_ms);
}

/***************************************************************************
  函数名称：
  功    能：在(x,y)位置处用指定颜色画一个指定粗细的点(用画实心圆来模拟)
  输入参数：const int x			：x坐标，左上角为(0,0)
            const int y			：y坐标，左上角为(0,0)
			const int thickness	：点的粗细，下限位1，上限不限(如过大会导致不完全填充)（有缺省值）
			const int RGB_value	：点的颜色（有缺省值）
  返 回 值：
  说    明：改进运行效率
***************************************************************************/
void hdc_point(const int x, const int y, const int thickness, const int RGB_value)
{
	int tn = thickness;
	if (tn < 1)
		tn = 1;		//处理下限
	/* 不卡点直径的上限，但是单上限超过一定大小是，画出的圆部分位置未实心 */

	const int tn_end = (tn <= 1) ? 1 : tn/2;

	int angle, level;
	int old_x1 = INT_MAX, old_y1 = INT_MAX, x1, y1;
	int count = 0;

	if (RGB_value != INVALID_RGB)
		hdc_set_pencolor(RGB_value);

	/* 用画圆的方式模拟粗点 */
	for (level = 1; level <= tn_end; level++) {
		for (angle = 0; angle <= 360; angle ++) {
			/* 注意，系统的坐标轴，0°在圆的最下方 */
			x1 = x + (int)(level * sin(angle * PI / 180));
			y1 = y - (int)(level * cos(angle * PI / 180));

			/* 当半径很小时，角度变化不会引起int型的x1/y1变化，因此加判断语句，避免重复画同一像素点 */
			if (x1 != old_x1 || y1 != old_y1) {
				old_x1 = x1;
				old_y1 = y1;
				hdc_base_point(x1, y1);
				++count;
			}
		}
	}
#if 0
	/* 放开此注释，可以看到一个粗点用了几个像素点组成 */
	cct_gotoxy(0, 41);
	printf("count=%d           ", count);
	getchar();
#endif
}

/* -------------------------------------------------------------------------
	给出下列函数的实现，函数名及参数表不准改动
	1、不需要调用系统的其他有关图形操作的函数
	2、下列函数的实现都基于hdc_base_point/hdc_base_line函数的组合
	3、想一想，是不是所有函数都需要给出独立的实现过程？应该先实现哪些函数？
	4、填充是实现中最复杂的部分
	5、系统的角度与函数参数中的角度含义相差180°
   ------------------------------------------------------------------------- */

/***************************************************************************
  函数名称：
  功    能：画线段
  输入参数：const int x1		：起点的x
            const int y1		：起点的y
			const int x2		：终点的x
			const int y2		：终点的y
			const int thickness	：线段的粗细（有缺省值）
			const int RGB_value	：线段的颜色（有缺省值）
  返 回 值：
  说    明：本函数可以用基于hdc_point的组合（速度慢）
                  也可以用hdc_base_point/hdc_base_line的组合（速度快）
***************************************************************************/
void hdc_line(const int x1, const int y1, const int x2, const int y2, const int thickness, const int RGB_value)
{
	if (RGB_value != 2147483647)
	{
		hdc_set_pencolor(RGB_value);
	}
	
	for (int i = 0; i < thickness/2; i++)
	{
		hdc_base_line(x1-i, y1, x2-i, y2);
	}
	for (int i = 0; i < thickness/2; i++)
	{
		hdc_base_line(x1 , y1-i, x2, y2-i);
	}
	hdc_point(x1, y1,thickness);
	hdc_point(x2, y2, thickness);

}

/***************************************************************************
  函数名称：
  功    能：给出三点的坐标，画一个三角形
  输入参数：const int x1		：第1个点的x
            const int y1		：第1个点的y
			const int x2		：第2个点的x
			const int y2		：第2个点的y
			const int x3		：第3个点的x
			const int y3		：第3个点的y
			bool filled			：是否需要填充（有缺省值）
			const int thickness	：边的粗细（有缺省值）
			const int RGB_value	：颜色（有缺省值）
  返 回 值：
  说    明：不判断三点是否共线，如果共线，划出一条直线即可
***************************************************************************/
void hdc_triangle(const int x1, const int y1, const int x2, const int y2, const int x3, const int y3, bool filled, const int thickness, const int RGB_value)
{
	if (RGB_value != 2147483647)
	{
		hdc_set_pencolor(RGB_value);
	}
	hdc_line(x1, y1, x2, y2, thickness);
	hdc_line(x2, y2, x3, y3, thickness);
	hdc_line(x3, y3, x1, y1, thickness);
	if (filled == true)
	{
		int miny = min(y1, min(y2, y3));
		int xa = min(y1, min(y2, y3)) == y1 ? x1 :
			     min(y1, min(y2, y3)) == y2 ? x2 : x3;
		int maxy = max(y1, max(y2, y3));
		int xc = max(y1, max(y2, y3)) == y1 ? x1 :
			     max(y1, max(y2, y3)) == y2 ? x2 : x3;
		int midy = y1 + y2 + y3 - maxy - miny;
		int xb = x1 + x2 + x3 - xa - xc;
		for (int ying = miny; ying < midy; ying++)
		{
			int xing1 = (ying - miny) * (xc - xa) / (maxy - miny) + xa;
			int xing2= (ying - miny) * (xb - xa) / (midy - miny) + xa;
			hdc_line(xing1, ying, xing2, ying);
		}
		for (int ying = midy; ying < maxy; ying++)
		{
			int xing1 = (ying - miny) * (xc - xa) / (maxy - miny) + xa;
			int xing2 = (ying - midy) * (xc - xb) / (maxy - midy) + xb;
			hdc_line(xing1, ying, xing2, ying);
		}
	}
}

/***************************************************************************
  函数名称：
  功    能：给出左上角坐标及宽度、高度，画出一个长方形
  输入参数：const int left_up_x			：左上角x
            const int left_up_y			：左上角y
			const int width				：宽度
			const int high				：高度
			const int rotation_angles	：以左上角为支点，与x轴的旋转倾角（向下转为正）
			bool filled					：是否需要填充（有缺省值）
			const int thickness			：边的粗细（有缺省值）
			const int RGB_value			：颜色（有缺省值）
  返 回 值：
  说    明：
***************************************************************************/
void hdc_rectangle(const int left_up_x, const int left_up_y, const int width, const int high, const int rotation_angles, const bool filled, const int thickness, const int RGB_value)
{
	if (RGB_value != 2147483647)
	{
		hdc_set_pencolor(RGB_value);
	}
	int x1 = left_up_x;
	int y1 = left_up_y;
	int x2 = int(x1 + width * cos(rotation_angles/180.0*PI));
	int y2 = int(y1 + width * sin(rotation_angles / 180.0 * PI));
	int x3 = int(x1 + high * cos(rotation_angles / 180.0 * PI+PI/2));
	int y3 = int(y1 + high * sin(rotation_angles / 180.0 * PI + PI / 2));
	int x4 = int(x2 + high * cos(rotation_angles / 180.0 * PI+PI/2));
	int y4 = int(y2 + high * sin(rotation_angles / 180.0 * PI+PI/2));
	hdc_line(x1, y1, x2, y2,thickness);
	hdc_line(x2, y2, x4, y4, thickness);
	hdc_line(x4, y4, x3, y3, thickness);
	hdc_line(x3, y3, x1, y1, thickness);
	if (filled == true)
	{
		int miny = min(y1, min(y2, min(y3, y4)));
		int xa = miny == y1 ? x1 :
			     miny == y2 ? x2 : 
			     miny==y3?x3:x4;
		int maxy = max(y1, max(y2, max(y3, y4)));
		int xd = maxy == y1 ? x1 :
			maxy == y2 ? x2 :
			maxy == y3 ? x3 : x4;
		int mid1y = max(min(y1, y2), min(y3, y4));
		int mid2y = min(max(y1, y2), max(y3, y4));

		if (mid1y > mid2y) swap(mid1y, mid2y);
		int xb= mid1y == y1 ? x1 :
			mid1y == y2 ? x2 :
			mid1y == y3 ? x3 : x4;
		int xc= mid2y == y1 ? x1 :
			mid2y == y2 ? x2 :
			mid2y == y3 ? x3 : x4;
		if (miny == mid1y)
		{
			for (int ying = miny; ying < maxy; ying++)
			{
				int xing1 = min(x1, min(x2, min(x3, x4)));
				int xing2 = max(x1, max(x2, max(x3, x4)));
				hdc_line(xing1, ying, xing2, ying);
			}
		}
		else if (mid1y == mid2y)
		{
			xc = x1 + x2 + x3 + x4 - xa - xb - xd;
			for (int ying = miny; ying < mid1y; ying++)
			{
				int xing1 = (ying - miny) * (xc - xa) / (mid2y - miny) + xa;
				int xing2 = (ying - miny) * (xb - xa) / (mid1y - miny) + xa;
				hdc_line(xing1, ying, xing2, ying);
			}
			for (int ying = mid2y; ying < maxy; ying++)
			{
				int xing1 = (ying - mid2y) * (xd - xc) / (maxy - mid2y) + xc;
				int xing2 = (ying - mid1y) * (xd - xb) / (maxy - mid1y) + xb;
				hdc_line(xing1, ying, xing2, ying);
			}
		}
		else {

			for (int ying = miny; ying < mid1y; ying++)
			{
				int xing1 = (ying - miny) * (xc - xa) / (mid2y - miny) + xa;
				int xing2 = (ying - miny) * (xb - xa) / (mid1y - miny) + xa;
				hdc_line(xing1, ying, xing2, ying);
			}
			for (int ying = mid1y; ying < mid2y; ying++)
			{
				int xing1 = (ying - miny) * (xc - xa) / (mid2y - miny) + xa;
				int xing2 = (ying - mid1y) * (xd - xb) / (maxy - mid1y) + xb;
				hdc_line(xing1, ying, xing2, ying);
			}
			for (int ying = mid2y; ying < maxy; ying++)
			{
				int xing1 = (ying - mid2y) * (xd - xc) / (maxy - mid2y) + xc;
				int xing2 = (ying - mid1y) * (xd - xb) / (maxy - mid1y) + xb;
				hdc_line(xing1, ying, xing2, ying);
			}
		}
	}

}

/***************************************************************************
  函数名称：
  功    能：给出左上角坐标及边长，画出一个长方形
  输入参数：const int left_up_x			：左上角x
			const int left_up_y			：左上角y
			const int length			：边长
			const int rotation_angles	：以左上角为支点，与x轴的旋转倾角（向下转为正）（有缺省值）
			const bool filled			：是否需要填充（有缺省值）
			const int thickness			：边的粗细（有缺省值）
			const int RGB_value			：颜色（有缺省值）
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void hdc_square(const int left_up_x, const int left_up_y, const int length, const int rotation_angles, const bool filled, const int thickness, const int RGB_value)
{
	hdc_rectangle(left_up_x, left_up_y, length, length, rotation_angles, filled, thickness, RGB_value);
}

/***************************************************************************
  函数名称：
  功    能：按照给出的参数画一段圆弧
  输入参数：const int point_x		：圆心的x
            const int point_y		：圆心的y
			const int radius		：半径
			const int angle_begin	：起始角度（以圆的最上方为0°，顺时针为正，注意：与系统坐标差了180°!!!）（有缺省值）
			const int angle_end		：结束角度（同上）（有缺省值）
			const int thickness		：粗细（有缺省值）
			const int RGB_value		：颜色（有缺省值）
  返 回 值：
  说    明：
***************************************************************************/
void hdc_arc(const int point_x, const int point_y, const int radius, const int angle_begin, const int angle_end, const int thickness, const int RGB_value)
{
	if (RGB_value != 2147483647)
	{
		hdc_set_pencolor(RGB_value);
	}
	int angle_b=angle_begin;
	int angle_e=angle_end;
	
	if (angle_b < -180)
	{
		angle_b += 360;
	}
	if (abs(angle_e - angle_b) >= 360)
	{
		angle_b = 0;
		angle_e = angle_b + 360;
	}
	if (angle_b > angle_e && angle_e <= 0)
	{
		angle_e += 360;

	}
	if (angle_b > angle_e && angle_e > 0)
	{
		for (int i = angle_b; i < 360; i++)
		{
			int x1 = int(point_x + radius * sin(i / 180.0 * PI));
			int y1 = int(point_y - radius * cos(i / 180.0 * PI));
			int x2 = int(point_x + radius * sin((i + 1) / 180.0 * PI));
			int y2 = int(point_y - radius * cos((i + 1) / 180.0 * PI));
			hdc_line(x1, y1, x2, y2, thickness);

		}
		for (int i = 0; i < angle_e; i++)
		{
			int x1 = int(point_x + radius * sin(i / 180.0 * PI));
			int y1 = int(point_y - radius * cos(i / 180.0 * PI));
			int x2 = int(point_x + radius * sin((i + 1) / 180.0 * PI));
			int y2 = int(point_y - radius * cos((i + 1) / 180.0 * PI));
			hdc_line(x1, y1, x2, y2, thickness);

		}
	}
	else
	{

		for (int i = angle_b; i < angle_e; i++)
		{
			int x1 = int(point_x + radius * sin(i / 180.0 * PI));
			int y1 = int(point_y - radius * cos(i / 180.0 * PI));
			int x2 = int(point_x + radius * sin((i + 1) / 180.0 * PI));
			int y2 = int(point_y - radius * cos((i + 1) / 180.0 * PI));
			hdc_line(x1, y1, x2, y2, thickness);

		}
	}
	

}

/***************************************************************************
  函数名称：
  功    能：按照给出的参数画一个扇形
  输入参数：const int point_x		：圆心的x
			const int point_y		：圆心的y
			const int radius		：半径
			const int angle_begin	：起始角度（以圆的最上方为0°，顺时针为正，注意：与系统坐标差了180°!!!）（有缺省值）
			const int angle_end		：结束角度（同上）（有缺省值）
			const bool filled		：是否需要填充（有缺省值）
			const int thickness		：粗细（有缺省值）
			const int RGB_value		：颜色（有缺省值）
  输入参数：
  返 回 值：
  说    明：当起始/结束角度差值为360的倍数时，不画两条边
***************************************************************************/
void hdc_sector(const int point_x, const int point_y, const int radius, const int angle_begin, const int angle_end, const bool filled, const int thickness, const int RGB_value)
{
	int x1 = int(point_x + radius * sin(angle_begin / 180.0 * PI));
	int y1 = int(point_y - radius * cos(angle_begin / 180.0 * PI));
	int x2 = int(point_x + radius * sin((angle_end + 1) / 180.0 * PI));
	int y2 = int(point_y - radius * cos((angle_end + 1) / 180.0 * PI));
	hdc_line(x1, y1, point_x, point_y, thickness, RGB_value);
	hdc_line(x2, y2, point_x, point_y, thickness, RGB_value);
	hdc_arc(point_x, point_y, radius, angle_begin, angle_end, thickness, RGB_value);
	int angle_b = angle_begin;
	int angle_e = angle_end;

	if (abs(angle_e - angle_b) >= 360)
	{
		angle_b = 0;
		angle_e = angle_b + 360;
	}
	if (angle_b < -180)
	{
		angle_b += 360;
	}
	if (angle_b > angle_e && angle_e <= 0)
	{
		angle_e += 360;

	}
	if (filled == true)
	{
		if (angle_b > angle_e&&angle_e>0)
		{
			int anglea = angle_b;
			int angleb = 360;
			int anglec = 0;
			int angled = angle_e;
			for (int ying = point_y - radius; ying <= point_y + radius + 1; ying++)
			{
				int a = 0;
				int xa = point_x, xb = point_x, xc = point_x, xd = point_x;
				int xing = int(sqrt(radius * radius - (ying - point_y) * (ying - point_y)));
				double angle1 = 180.0 / PI * acos(double(point_y - ying) / radius);
				double angle2 = 360 - angle1;
				if (angle1 >= anglea && angle1 <= angleb || angle1 >= anglec && angle1 <= angled)
				{
					xa = xing + point_x;
					a++;
				}
				if (angle2 >= anglea && angle2 <= angleb || angle2 >= anglec && angle2 <= angled)
				{
					xb = point_x - xing;
					a++;
				}
				if (ying >= min(y1, point_y) && ying <= max(y1, point_y)&&a>0)
				{
					xc = (ying - y1) * (point_x - x1) / (point_y - y1) + x1;
				}
				if (ying >= min(y2, point_y) && ying <= max(y2, point_y)&&a>0)
				{
					xd = (ying - y2) * (point_x - x2) / (point_y - y2) + x2;
				}
				int a1 = min(xa, min(xb, min(xc, xd)));
				int a4 = max(xa, max(xb, max(xc, xd)));
				int a2 = max(min(xa, xb), min(xc, xd));
				int a3 = min(max(xa, xb), max(xc, xd));
				if (a2 > a3) swap(a2, a3);


				hdc_line(a1, ying, a2, ying, thickness, RGB_value);
				hdc_line(a3, ying, a4, ying, thickness, RGB_value);
			}

		}
		else
		{
			for (int ying = point_y - radius; ying <= point_y + radius + 1; ying++)
			{
				int xa = 0, xb = 0, xc = 0, xd = 0;
				int xing = int(sqrt(radius * radius - (ying - point_y) * (ying - point_y)));
				double angle1 = 180.0 / PI * acos(double(point_y - ying) / radius);
				double angle2 = 360 - angle1;
				if (angle_b < 0 && angle_e>0)
				{
					angle2 = -angle1;
					if (angle1 > abs(angle_b))
					{
						angle2 = 360 - angle1;
					}
				}
				int a = 0;
				if (angle1 > angle_b && angle1 < angle_e)
				{
					xa = xing + point_x;
				}
				if (angle2 > angle_b && angle2 < angle_e)
				{
					xb = point_x - xing;
				}
				if (ying > min(y1, point_y) && ying < max(y1, point_y))
				{
					xc = (ying - y1) * (point_x - x1) / (point_y - y1) + x1;
				}
				if (ying > min(y2, point_y) && ying < max(y2, point_y))
				{
					xd = (ying - y2) * (point_x - x2) / (point_y - y2) + x2;
				}
				int a1 = min(xa, min(xb, min(xc, xd)));
				int a4 = max(xa, max(xb, max(xc, xd)));
				int a2 = max(min(xa, xb), min(xc, xd));
				int a3 = min(max(xa, xb), max(xc, xd));
				if (a2 > a3) swap(a2, a3);
				if (a1 != 0)
				{
					hdc_line(a1, ying, a2, ying, thickness, RGB_value);
				}
				if (a3 != 0)
				{
					hdc_line(a3, ying, a4, ying, thickness, RGB_value);
				}
				if (a1 == a2 && a1 != 0)
				{
					hdc_line(a1, ying, a3, ying, thickness, RGB_value);
					hdc_line(a2, ying, a4, ying, thickness, RGB_value);
				}

			}
		}
	}
	
}

/***************************************************************************
  函数名称：
  功    能：按照给出的参数画一个圆
  输入参数：const int point_x		：圆心的x
			const int point_y		：圆心的y
			const int radius		：半径
			const bool filled		：是否需要填充（有缺省值）
			const int thickness		：粗细（有缺省值）
			const int RGB_value		：颜色（有缺省值）
  返 回 值：
  说    明：
***************************************************************************/
void hdc_circle(const int point_x, const int point_y, const int radius, const bool filled, const int thickness, const int RGB_value)
{
	hdc_arc(point_x, point_y, radius, 0, 360, thickness, RGB_value);
	if (filled == 1)
	{
		hdc_sector(point_x, point_y, radius, 0, 360, filled, thickness, RGB_value);
	}
}

/***************************************************************************
  函数名称：
  功    能：按照给出的参数画一个椭圆
  输入参数：const int point_x			：圆心的x
			const int point_y			：圆心的y
			const int radius_a			：平行于X轴的半径
			const int radius_b			：平行于Y轴的半径
			const int rotation_angles	：以圆心为支点，与x轴的旋转倾角（向下转为正）（有缺省值）
			const bool filled			：是否需要填充（有缺省值）
			const int thickness			：粗细（有缺省值）
			const int RGB_value			：颜色（有缺省值）
  返 回 值：
  说    明：
***************************************************************************/
void hdc_ellipse(const int point_x, const int point_y, const int radius_a, const int radius_b, const int rotation_angles, const bool filled, const int thickness, const int RGB_value)
{
	int a = radius_a > radius_b ? radius_a : radius_b/2;
	int b = radius_a > radius_b ? radius_b : radius_a/2;
	for (int i = 0; i < 360; i++)
	{
		int x = int(point_x+a * cos(i / 180.0 * PI) * cos(rotation_angles * PI / 180)-b* sin(i / 180.0 * PI) * sin(rotation_angles * PI / 180));
		int y= int(point_y+a * cos(i / 180.0 * PI) * sin(rotation_angles * PI / 180) + b * sin(i / 180.0 * PI) * cos(rotation_angles * PI / 180));
		int xx= int(point_x + a * cos((i+1) / 180.0 * PI) * cos(rotation_angles * PI / 180) - b * sin((i+1) / 180.0 * PI) * sin(rotation_angles * PI / 180));
		int yy = int(point_y+a * cos((i + 1) / 180.0 * PI) * sin(rotation_angles * PI / 180) + b * sin((i + 1) / 180.0 * PI) * cos(rotation_angles * PI / 180));
		hdc_line(x, y, xx, yy, thickness, RGB_value);
	}
	if (filled == 1)
	{
		double A = cos(rotation_angles * PI / 180) * cos(rotation_angles * PI / 180) / a / a + sin(rotation_angles * PI / 180) * sin(rotation_angles * PI / 180) / b / b;
		
		for (int ying = -a;ying<=  a;ying++)
		{
			double B = 2 * ying * sin(rotation_angles * PI / 180) * cos(rotation_angles * PI / 180) * (double(1) / a / a - double(1) / b / b);
			double C = ying * ying * sin(rotation_angles * PI / 180) * sin(rotation_angles * PI / 180) / a / a + ying * ying * cos(rotation_angles * PI / 180) * cos(rotation_angles * PI / 180) / b / b - 1;
			int x1 = int((-B + sqrt(B * B - 4 * A * C)) / 2 / A);
			int x2 = int((-B - sqrt(B * B - 4 * A * C)) / 2 / A);
			hdc_line(point_x+x1, ying+point_y, point_x+x2, ying+point_y, thickness, RGB_value);
		}
	}
}

#endif !HDC_SERIES_BY_TEACHER
