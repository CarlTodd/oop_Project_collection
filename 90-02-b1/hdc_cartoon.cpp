/*计科 秦姝玥 2453172*/
#include <iostream>
#include <math.h>
#include<Windows.h>
#include<conio.h>
#include "../include/cmd_hdc_tools.h"
using namespace std;
static void hair(const int base_x, const int base_y)
{
	hdc_set_pencolor(RGB(1, 1, 1));
	hdc_rectangle(base_x + 230, base_y + 100, 190, 30, 0, 1);
}
static void face(const int base_x, const int base_y)
{
	hdc_set_pencolor(RGB(255, 214, 178));
	
	
	hdc_triangle(base_x + 200, base_y + 200, base_x + 200, base_y + 400, base_x + 450, base_y + 400,1);
	hdc_triangle(base_x + 450, base_y + 400, base_x + 200, base_y + 200, base_x + 450, base_y + 200,1);
	hdc_triangle(base_x + 170, base_y + 200, base_x + 200, base_y + 200, base_x + 170, base_y + 370, 1);
	hdc_triangle(base_x + 200, base_y + 370, base_x + 170, base_y + 370, base_x + 200, base_y + 200, 1);
	hdc_triangle(base_x + 170+280, base_y + 200, base_x + 200 + 280, base_y + 200, base_x + 170 + 280, base_y + 370, 1);
	hdc_triangle(base_x + 200 + 280, base_y + 370, base_x + 170 + 280, base_y + 370, base_x + 200 + 280, base_y + 200, 1);
	hdc_set_pencolor(RGB(147, 226, 100));
	hdc_triangle(base_x + 245, base_y + 280, base_x + 275, base_y + 280, base_x + 245, base_y + 340, 1);
	hdc_triangle(base_x + 245, base_y + 340, base_x + 275, base_y + 340, base_x + 275, base_y + 280, 1);
	hdc_triangle(base_x + 245+130, base_y + 280, base_x + 275 + 130, base_y + 280, base_x + 245 + 130, base_y + 340, 1);
	hdc_triangle(base_x + 245 + 130, base_y + 340, base_x + 275 + 130, base_y + 340, base_x + 275 + 130, base_y + 280, 1);
	
	hdc_set_pencolor(RGB(99, 42, 10));
}
static void king(const int base_x, const int base_y)
{
	hdc_set_pencolor(RGB(255, 205, 96));
	hdc_triangle(base_x + 200, base_y + 355, base_x + 200, base_y + 400, base_x + 275, base_y + 400, 1);
	hdc_rectangle(base_x + 170, base_y + 250,30,105,0,1);
	hdc_square(base_x + 170, base_y + 190, 60, 0, 1);
	hdc_triangle(base_x + 170, base_y + 190, base_x + 230, base_y + 190, base_x + 230, base_y + 100, 1);
	hdc_rectangle(base_x + 230, base_y + 130, 190, 90, 0, 1);
	hdc_triangle(base_x + 420, base_y + 100, base_x + 420 , base_y + 190, base_x + 480, base_y + 190, 1);
	hdc_rectangle(base_x + 170+250+30, base_y + 250, 30, 105, 0, 1);
	hdc_square(base_x + 170+250, base_y + 190, 60, 0, 1);
	hdc_triangle(base_x + 170 + 250 + 30, base_y + 355, base_x + 170 + 250 + 30, base_y + 355+45, base_x + 170 + 250 + 30-75, base_y + 355 + 45,1);
	hdc_rectangle(base_x + 310, base_y + 210, 30, 60, 0, 1);

	hdc_rectangle(base_x + 170, base_y + 130-30, 30, 30, 0, 1);
	hdc_rectangle(base_x + 170-30, base_y + 130 - 100, 30, 70, 0, 1);
	hdc_triangle(base_x + 230, base_y + 100, base_x + 120, base_y + 100, base_x + 170, base_y + 190, 1);
	hdc_triangle(base_x + 230, base_y + 100, base_x + 120, base_y + 100, base_x + 170 - 30, base_y + 130 - 100, 1);
	hdc_triangle( base_x + 170 - 30, base_y + 130 - 100, base_x + 170 +30, base_y + 130 - 100 , base_x + 170 + 30, base_y -50 ,1);
	hdc_rectangle(base_x + 450, base_y + 130 - 30, 30, 30, 0, 1);
	hdc_rectangle(base_x + 450 + 30, base_y + 130 - 100, 30, 70, 0, 1);
	hdc_triangle(base_x + 420, base_y + 100, base_x + 530, base_y + 100, base_x + 480, base_y + 190, 1);
	hdc_triangle(base_x + 420, base_y + 100, base_x + 530, base_y + 100, base_x + 480 + 30, base_y + 130 - 100, 1);
	hdc_triangle(base_x + 480 + 30, base_y + 130 - 100, base_x + 480 - 30, base_y + 130 - 100, base_x + 480 - 30, base_y - 50, 1);
	
	hdc_set_pencolor(RGB(86, 125, 58));//深绿
	hdc_rectangle(base_x + 310, base_y + 210, 30, 30, 0, 1);
	hdc_rectangle(base_x + 310-30, base_y + 210-60, 30, 60, 0, 1);
	hdc_rectangle(base_x + 310 + 30, base_y + 210 - 60, 30, 60, 0, 1);

	hdc_set_pencolor(RGB(99, 42, 10));//棕色
	hdc_triangle(base_x + 200, base_y + 355, base_x + 200, base_y + 400, base_x + 275, base_y + 400);
	hdc_rectangle(base_x + 170, base_y + 250, 30, 105, 0);
	hdc_square(base_x + 170, base_y + 190, 60, 0);
	hdc_triangle(base_x + 170, base_y + 190, base_x + 230, base_y + 190, base_x + 230, base_y + 100);
	hdc_rectangle(base_x + 230, base_y + 130, 190, 90, 0);
	hdc_triangle(base_x + 420, base_y + 100, base_x + 420, base_y + 190, base_x + 480, base_y + 190);
	hdc_rectangle(base_x + 170 + 250 + 30, base_y + 250, 30, 105, 0);
	hdc_square(base_x + 170 + 250, base_y + 190, 60, 0);
	hdc_triangle(base_x + 170 + 250 + 30, base_y + 355, base_x + 170 + 250 + 30, base_y + 355 + 45, base_x + 170 + 250 + 30 - 75, base_y + 355 + 45);
	hdc_rectangle(base_x + 310, base_y + 210, 30, 60, 0);
	hdc_rectangle(base_x + 310, base_y + 210, 30, 30, 0);
	hdc_rectangle(base_x + 310 - 30, base_y + 210 - 60, 30, 60, 0);
	hdc_rectangle(base_x + 310 + 30, base_y + 210 - 60, 30, 60, 0);
	hdc_rectangle(base_x + 170, base_y + 130 - 30, 30, 30, 0);
	hdc_rectangle(base_x + 170 - 30, base_y + 130 - 100, 30, 70, 0);
	hdc_rectangle(base_x + 450, base_y + 130 - 30, 30, 30, 0);
	hdc_rectangle(base_x + 450 + 30, base_y + 130 - 100, 30, 70, 0);

}
void hdc_draw_cartoon_2453172(const int base_x, const int base_y)
{
	hdc_cls();
	hdc_set_pencolor(RGB(1,1,1));
	hdc_point(base_x, base_y, 7);
	face(base_x, base_y);
	king(base_x, base_y);
	hair(base_x, base_y);
	Sleep(100000);
}