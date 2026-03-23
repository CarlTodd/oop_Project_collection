/*计科 秦姝玥 2453172*/
#include <iostream>
#include <math.h>
#include<Windows.h>
#include<conio.h>
#include "../include/cmd_hdc_tools.h"
using namespace std;

static const double PI = 3.14159;
const int X0 = 400;
const int Y0 = 400;
const int paper = 200;
const int yz = 1000;
const int line = 200;
void hdc_draw_Mathematical_curve_2453172()
{
	hdc_cls();
	int angle = 90;
	int a = 80;
	int b = 60;
	int c = 50;
	for (; 1;)
	{
		hdc_cls();
		hdc_set_pencolor(0, 0, 0);
		hdc_line(X0, int(Y0 - line * sin(angle / 180.0 * PI)/2), X0, int(Y0 + line * sin(angle / 180.0 * PI)/2));
		hdc_set_pencolor(0, 0, 0);
		for (int z = 400; z >= 300; z -= 10)
		{
			double point_x = X0;
			double point_y = Y0 - (Y0 - z) * sin(angle / 180.0 * PI);
			double k = sqrt(1 + double(z - Y0) * (z - Y0) / c / c);
			double twist_a = a * k;
			double twist_b = b * cos(angle / 180.0 * PI) * k;
			hdc_ellipse(int(point_x), int(point_y), int(twist_a), int(twist_b));

			double point_x2 = X0;
			double point_y2 = Y0 - (Y0 - z + 10) * sin(angle / 180.0 * PI);
			k = sqrt(1 + double(z - 10 - Y0) * (z - 10 - Y0) / c / c);
			double twist_a2 = a * k;
			double twist_b2 = b * cos(angle / 180.0 * PI) * k;
			hdc_ellipse(int(point_x), int(point_y), int(twist_a), int(twist_b));
			for (int i = 0; i < 360; i += 10)
			{
				double x1 = twist_a * cos(i / 180.0 * PI);
				double y1 = cos(angle / 180.0 * PI) * (twist_b * sin(i / 180.0 * PI));
				double x2 = twist_a2 * cos(i / 180.0 * PI);
				double y2 = cos(angle / 180.0 * PI) * (twist_b2 * sin(i / 180.0 * PI));
				hdc_line(int(point_x + x1), int(point_y + y1), int(point_x2 + x2), int(point_y2 + y2));
			}

		}
		for (int z = 400; z <= 500; z += 10)
		{
			double point_x = X0;
			double point_y = Y0 + (z - Y0) * sin(angle / 180.0 * PI);
			double k = sqrt(1 + double(z - Y0) * (z - Y0) / c / c);
			double twist_a = a * k;
			double twist_b = b * cos(angle / 180.0 * PI) * k;
			hdc_ellipse(int(point_x), int(point_y), int(twist_a), int(twist_b));
			double point_x2 = X0;
			double point_y2 = Y0 - (Y0 - z - 10) * sin(angle / 180.0 * PI);
			k = sqrt(1 + double(z + 10 - Y0) * (z + 10 - Y0) / c / c);
			double twist_a2 = a * k;
			double twist_b2 = b * cos(angle / 180.0 * PI) * k;
			hdc_ellipse(int(point_x), int(point_y), int(twist_a), int(twist_b));
			for (int i = 0; i < 360; i += 10)
			{
				double x1 = twist_a * cos(i / 180.0 * PI);
				double y1 = cos(angle / 180.0 * PI) * (twist_b * sin(i / 180.0 * PI));
				double x2 = twist_a2 * cos(i / 180.0 * PI);
				double y2 = cos(angle / 180.0 * PI) * (twist_b2 * sin(i / 180.0 * PI));
				hdc_line(int(point_x + x1), int(point_y + y1), int(point_x2 + x2), int(point_y2 + y2));
			}
		}
		cct_gotoxy(50, 50);
		cout << "此时角度为" << 90 - angle << ",按w向正上方倾斜，按s向正前方倾斜" << endl;
		cout << " 按i和k调节单叶双曲面a值大小，按q停止";
		char ch = _getch();
		if (angle >= 0 && angle <= 90)
		{
			if (ch == 's'&& angle > 0)
			{
				angle -= 10;
			}
			else if (ch == 'w'&& angle < 90)
			{
				angle += 10;
			}
		}
		if (ch == 'i')
		{
			a += 5;
		}
		else if (ch == 'k')
		{
			a -= 5;
		}
		else if (ch == 'q')
		{
			return;
		}

	}


}