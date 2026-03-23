/* 2453172 秦姝玥 计科 */  
#include <iostream>
#include<iomanip>
#include "../include/cmd_console_tools.h"
#include "../include/cmd_hdc_tools.h"
#include "90-01-b1-hanoi_const_value.h"
#include<Windows.h>
#include <conio.h>
#include"90-01-b1-hanoi.h"
#include"../include/simple_menu.h"
using namespace std;
/* ----------------------------------------------------------------------------------

     本文件功能：
	1、放main函数
	2、初始化屏幕
	3、调用菜单函数（hanoi_menu.cpp中）并返回选项
	4、根据选项调用菜单各项对应的执行函数（hanoi_multiple_solutions.cpp中）

     本文件要求：
	1、不允许定义全局变量（含外部全局和静态全局，const及#define不在限制范围内）
	2、静态局部变量的数量不限制，但使用准则也是：少用、慎用、能不用尽量不用
	3、按需加入系统头文件、自定义头文件、命名空间等

   ----------------------------------------------------------------------------------- */

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
int main() 
{
    cout << "请确认当前cmd窗口的大小为40行*120列以上，字体为新宋体/16，按C继续，Q退出" << endl;
    while (1) {
        char ch = _getch();
        if (ch == 'C' || ch == 'c')
            break;
        if (ch == 'Q' || ch == 'q')
            return 0;
    }
    for (; 1;)
    {
        
        const char* me[] = {
            "-------------------------------------\n",
            "1.基本解\n",
            "2.基本解(步数记录)\n",
            "3.内部数组显示(横向)\n",
             "4.内部数组显示(纵向 + 横向)\n",
             "5.图形解 - 预备 - 画三个圆柱\n",
             "6.图形解 - 预备 - 在起始柱上画n个盘子\n",
             "7.图形解 - 预备 - 第一次移动\n",
             "8.图形解 - 自动移动版本\n",
             "9.图形解 - 游戏版\n",
             "0.退出\n",
             "-------------------------------------\n",
             NULL
        };
        const char choice[] = "1234567890";
        int mod = simple_menu(me,choice);
        if (mod == 48)
            return 0;
        int n=0;
        char src=0, tmp = 0, dst=0;
        if (mod != 53)
        {


            cout << endl;
            
            for (; 1;)
            {
                cout << "请输入汉诺塔的层数(1-10)" << endl;
                cin >> n;

                if (cin.good() == 1 && n > 0 && n < 11)
                    break;
                cin.clear();
                cin.ignore(10000, '\n');
            }
            for (; 1;)
            {
                cout << "请输入起始柱(A-C)" << endl;
                cin >> src;
                cin.clear();
                cin.ignore(10000, '\n');
                if (cin.good() == 1 && src == 'A' || src == 'B' || src == 'C' || src == 'a' || src == 'b' || src == 'c')
                    break;

            }
            for (; 1;)
            {
                cout << "请输入目标柱(A-C)" << endl;
                cin >> dst;
                cin.clear();
                cin.ignore(10000, '\n');
                if (cin.good() == 1 && dst != src && dst == 'A' || dst == 'B' || dst == 'C' || dst == 'a' || dst == 'b' || dst == 'c')
                    break;
                else if (cin.good() == 1 && dst == src)
                    cout << uppercase << "目标柱(" << dst << ")不能与起始柱(" << src << ")相同" << endl;

            }
            if (src > 96)
                src = src - 32;
            if (dst > 96)
                dst = dst - 32;
            if (src == 'A' && dst == 'B' || src == 'B' && dst == 'A')
                tmp = 'C';
            else if (src == 'A' && dst == 'C' || src == 'C' && dst == 'A')
                tmp = 'B';
            if (src == 'B' && dst == 'C' || src == 'C' && dst == 'B')
                tmp = 'A';
        }
        /*起始柱初始化*/   
        ini(n, src);
        mode(mod, n, src, tmp, dst);
        cct_gotoxy(Status_Line_X, Status_Line_Y + 1);
        cout << "按回车键继续";
        for (; 1;)
        {
            char end = _getch();
            if (end == 13)
            {
                cct_cls();
                break;
            }
               
        }
    }
    

    
    
        
    
    
	return 0;
}