/*2453172 秦姝玥 计科*/
#pragma once

/* 将所有const常量定义的头文件包含进来 */
#include "90-01-b1-hanoi_const_value.h"
#include"../include/simple_menu.h"

/* ------------------------------------------------------------------------------------------------------

     本文件功能：
	1、为了保证 hanoi_main.cpp/hanoi_menu.cpp/hanoi_multiple_solutions.cpp 能相互访问函数的函数声明
	2、一个以上的cpp中用到的宏定义（#define）或全局只读（const）变量，个数不限
	3、可以参考 cmd_console_tools.h 的写法（认真阅读并体会）
   ------------------------------------------------------------------------------------------------------ */


const int   win_width = 1400, win_high = 900;	//设定屏幕宽度
const int   win_bgcolor = 0, win_fgcolor = 0;
const int   color[] = { 0x00FF0000, 0x0000FF00, 0x000000FF }; //R G B

extern int step ;
extern int a[11], b[11] , c[11] ;
extern int topa , topb , topc;
extern int ttt ;




void condi(int mode, int n, char src, char dst, int time);
int ini(int n, char src);
void iniagain();
void timein(int m);
int mode(int m, int n, char src, char tmp, char dst);
void hanoi(int m, int n, char src, char tmp, char dst);
void moveprint(int m, int n, char src, char tmp, char dst);
void print(int mode, int n, char s, char t, char d);
int a1(int m, char n, char p);
int a2(int m, char n, char p);
void a3(int w, int m, char n, char p);
void a4(int m, char n, char p, int x, int y);
void a5();
void a6(char src);
int pointget(char p);
int panget(char p);
void movepan(char src, char dst);
void a7(char src, char tmp, char dst);
void a8(int n, char src, char tmp, char dst);
void a9(int n, char src, char tmp, char dst);
void speed(int t, int m);