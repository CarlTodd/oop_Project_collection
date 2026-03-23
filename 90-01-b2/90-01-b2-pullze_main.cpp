/* 2453172 秦姝玥 计科 */
#include<iostream>
#include "../include/cmd_console_tools.h"
#include"90-01-b2-pullze.h"
#include"../include/simple_menu.h"
;
using namespace std;
/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/

/* 提示：空文件，仅为了提醒你不要忘记首行 && 不要把文件名弄错 */
int main()
{
	for (; 1;)
	{
		cct_cls();
		int w, h, ww, hh;
		cct_getconsoleborder(w, h, ww, hh);
		int m;
		cct_cls();
		cct_setfontsize("仿宋", 18);
		const char* me[] = {
			"---------------------------------------------------------\n" ,
		  "A.内部数组，原样输出\n"  ,
		  "B.内部数组，生成提示行列并输出\n" ,
		  "C.内部数组，游戏版\n" ,
		  "--------------------------------------------------------\n" ,
		  "D.n*n的框架(无分隔线)，原样输出\n" ,
		  "E.n*n的框架(无分隔线)，含提示行列\n" ,
		  "F.n*n的框架(无分隔线)，显示初始状态，鼠标移动可显示坐标\n" ,
		  "G.cmd图形界面完整版(无分隔线)\n" ,
		  "--------------------------------------------------------\n" ,
		  "H.n*n的框架(有分隔线)，原样输出\n" ,
		  "I.n*n的框架(有分隔线)，含提示行列\n" ,
		  "J.n*n的框架(有分隔线)，显示初始状态，鼠标移动可显示坐标\n" ,
		  "K.cmd图形界面完整版(有分隔线)\n" ,
		  "--------------------------------------------------------\n",
		  " Q.退出\n",
		  "---------------------------------------------------------\n" ,
		  "[请选择:]",
		  NULL
		};
		const char choice[] = "ABCDEFGHIJKQabcdefghijkq";
		m=simple_menu(me,choice);
		if (m >=97 )
		{
			m -= 32;
		}
		if (m == 80)
		{
			return 0;
		}
		int n;
		cct_cls();
		n = matix();
		int g[225] = { 0 };
		srand((unsigned int)(time(0)));
		int b = rand() % 5+10;
		for (int i = 0; i < b;)
		{
			int x = rand() % 5;
			int y = rand() % 5;
			if (g [ x * 15 + y] == 0)
			{
				g[x * 15 + y] = 1;
				i++;
			}
		}
		int p = n/5*n/5*(rand() % 5 + 10);
		for (int i = 0; i < p;)
		{
			int x = rand() % 15;
			int y = rand() % 15;
			if (g[x * 15 + y] == 0)
			{
				g[x * 15 + y] = 1;
				i++;
			}
		}
		

		a(m, n, g);
		cct_setconsoleborder(w, h, ww, hh);
	}
	
}