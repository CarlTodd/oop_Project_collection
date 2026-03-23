/* 2453172 秦姝玥 计科 */
#include <iostream>
#include<iomanip>
#include "../include/cmd_console_tools.h"
#include "../include/cmd_hdc_tools.h"
#include "90-01-b1-hanoi_const_value.h"
#include<Windows.h>
#include <conio.h>
#include"90-01-b1-hanoi.h"
using namespace std;
int step = 0;
int a[11] = { 0 }, b[11] = { 0 }, c[11] = { 0 };
int topa = 0, topb = 0, topc = 0;
int ttt = 0;


/* ----------------------------------------------------------------------------------

     本文件功能：
	1、存放被 hanoi_main.cpp 中根据菜单返回值调用的各菜单项对应的执行函数

     本文件要求：
	1、不允许定义外部全局变量（const及#define不在限制范围内）
	2、允许定义静态全局变量（具体需要的数量不要超过文档显示，全局变量的使用准则是：少用、慎用、能不用尽量不用）
	3、静态局部变量的数量不限制，但使用准则也是：少用、慎用、能不用尽量不用
	4、按需加入系统头文件、自定义头文件、命名空间等

   ----------------------------------------------------------------------------------- */

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void condi(int mode,int n,char src,char dst,int time)
{
    cct_gotoxy(Status_Line_X, Status_Line_Y);
    if (mode == 4)
    {
        cout << "从 " << src << " 移动到 " << dst << "，共 " << n << "层，延时设置为" << time << "ms" << endl;
        
    }
    if (mode == 6||mode==7)
    {
        cout << "从 " << src << " 移动到 " << dst << "，共 " << n << "层" << endl;
    }
    if (mode == 8)
    {
        cout << "从 " << src << " 移动到 " << dst << "，共 " << n << "层，延时设置为" << time << "（前7步，后面自动变为0ms）" << endl;
    }
    if (mode == 9)
    {
        cout << endl;
    }
}
int ini(int n,char src)
{
    int i=0, m;
    if (src == 'A')
    {
        for (i = 0, m = n; m > -1; i++)
        {
            a[i] = m;
            m = m - 1;
        }
        topa = i-1;
    }
    if (src == 'B')
    {
        for (i = 0, m = n; m >-1; i++)
        {
            b[i] = m;
            m = m - 1;
        }
        topb = i - 1;
    }
    if (src == 'C')
    {
        for (i = 0, m = n; m > -1; i++)
        {
            c[i] = m;
            m = m - 1;
        }
        topc = i - 1;
    }
    
    return 0;
}
void iniagain()
{
    step = 0;
    for (int i = 0; i < 10; i++)
    {
        a[i] = 0;
    }
    topa = 0;
    for (int i = 0; i < 10; i++)
    {
        b[i] = 0;
    }
    topb = 0;
    for (int i = 0; i < 10; i++)
    {
        c[i] = 0;
    }
    topc = 0;
}
void timein(int m)
{
    if (m == 4)
    {
        for (; 1;)
        {
            cout << "请输入移动速度(0-200：0-按回车单步演示 1-200:延时1-200ms)";
            cin >> ttt;
            if (cin.good() == 1 && ttt<201 && ttt>-1)
            {
                break;
            }
            cin.clear();
            cin.ignore(1026, '\n');
        }
    }
    if (m == 7||m==8||m==9)
    {
        for (; 1;)
        {
            cout << "请输入移动速度(0-1：0-按回车单步演示 1:延时1ms)";
            cin >> ttt;
            if (cin.good() == 1 && ttt<2 && ttt>-1)
            {
                break;
            }
            cin.clear();
            cin.ignore(1026, '\n');
        }
    }
}
/*用来调用不同模式的汉诺塔*/
int mode(int m, int n, char src, char tmp, char dst)
{
    iniagain();

    cout << endl;
    ini(n, src);
    int t = 0;
    m = m - 48;
    if (m==1||m==2||m==3)
    {
        step = 1;
        hanoi(m, n, src, tmp, dst);
    }
    
    else if (m == 4||m==8)
    {
        timein(m);
        cct_cls();
        condi(m, n, src, dst,ttt);
        hanoi(m, n, src, tmp, dst);
    }
    else if (m == 5)
    {
        cct_cls();
        a5();
    }
    else if (m == 6)
    {
        cct_cls();
        
        condi(6, n, src, dst,ttt);
        a6(src);
    }
    else if (m == 7)
    {
        
        timein(m);
        cct_cls();
        condi(7, n, src, dst,ttt);
        a7(src, tmp, dst);
    }
    
    else if (m == 9)
    {
        timein(m);
        cct_cls();
        condi(9, n, src,dst,ttt);
        a9(n, src, tmp, dst);
    }
    
    return 0;
}
/*在汉诺塔中调用不同的打印函数moveprint*/
void hanoi(int m,int n, char src, char tmp, char dst)
{
    if (n == 1)
    {
        moveprint(m, n, src, tmp ,dst);
        return;
    }
    else
    {
        hanoi(m,  n - 1, src, dst, tmp);
        moveprint(m, n, src, tmp,dst);
        return hanoi(m,  n - 1, tmp, src, dst);
    }
}
/*数组的变化函数，并且按模式打印*/
void moveprint(int m,int n, char src,char tmp, char dst)
{
    int p=0;
    if (step == 0&&m!=9)
    {
        print(m, n, src, tmp, dst);
    }
    if ( m==8&&step!=0)
    {
        print(m, n, src, tmp, dst);
    }
    if (src == 'A')
    {
        p = a[topa - 1];
        a[topa - 1] = 0;
        topa--;
    }
    if (src == 'B')
    {
        p = b[topb - 1];
        b[topb - 1] = 0;
        topb--;
    }
    if (src == 'C')
    {
        p = c[topc - 1];
        c[topc - 1] = 0;
        topc--;
    }
    if (dst == 'A')
    {
        a[topa] = p;
        topa++;
    }
    if (dst == 'B')
    {
        b[topb] = p;
        topb++;
    }
    if (dst == 'C')
    {
        c[topc] = p;
        topc++;
    }
    if (m != 9 &&m!=8&&m!=4)
    {
        print(m, n, src, tmp, dst);
    }
    step++;
    if (m==4)
    {
        print(m, n, src, tmp, dst);
    }
    if (m == 8)
    {
        hdc_set_pencolor(RGB(255, 255, 255));
        a4(n, src, dst, MenuItem8_Start_X, MenuItem8_Start_Y);
    }
    
}
/*各种模式的打印函数*/
void print(int mode, int n, char s, char t,char d)
{

    if (mode == 1)
    {
        a1(n,s,d);
    }
    else if (mode == 2)
    {
        a2(n, s, d);
    }
    else if (mode == 3)
    {
        a3(1,n, s, d);
    }
    else if (mode == 4)
    {
        a4(n, s, d, MenuItem4_Start_X, MenuItem4_Start_Y);
    }
    else if (mode == 8)
    {
        a8( n, s, t, d);

    }
    else if (mode == 9)
    {
        
        a9(n, s, t, d);
    }
}
int a1(int m, char n, char p)
{
    cout << m << "# " << n << "-->" << p << endl;
    return 0;
}
int a2(int m, char n, char p)
{
    cout << "第" << setw(4) << step << " 步";
    cout << "(" << setw(2) << m << "#: " << n << "-->" << p << ")" << endl;
    return 0;
}
void a3(int w,int m, char n, char p)
{
    if (step == 0)
    {
        cout << "初始   ：" ;
    }
    else
    {
        cout << "第" << setw(4) << step << "步 ";
    }
    if (w == 1)
    {
        cout << "(" << setw(2) << m << "#: " << n << "-->" << p << ")  ";
    }
    int i;
    cout << " A:";
    for (i = 0; i < 10; i++)
    {
        if (a[i]!= 0)
        {
            cout << setw(2) << a[i];
        }
        else
        {
            cout << "  ";
        }
    }

    cout << " B:";
    for (i = 0; i < 10; i++)
    {
        if (b[i] != 0)
        {
            cout << setw(2) << b[i];
        }
        else
        {
            cout << "  ";
        }
    }

    cout << " C:";
    for (i = 0; i < 10; i++)
    {
        if (c[i] != 0)
        {
            cout << setw(2) << c[i];
        }
        else
        {
            cout << "  ";
        }
    }
    cout << endl;

}
void a4(int m, char n, char p,int x,int y)
{
    cct_gotoxy(x + Underpan_A_X_OFFSET-2, y + Underpan_A_Y_OFFSET-1);
    for (int i = 0; i < 2 * Underpan_Distance + 7; i++)
    {
        cout << "=";
    }
    cct_gotoxy(x + Underpan_A_X_OFFSET, y+ Underpan_A_Y_OFFSET);
    cout << "A";
    cct_gotoxy(x + Underpan_A_X_OFFSET+ Underpan_Distance, y + Underpan_A_Y_OFFSET);
    cout << "B";
    cct_gotoxy(x + Underpan_A_X_OFFSET+ Underpan_Distance*2, y + Underpan_A_Y_OFFSET);
    cout << "C";
    /*a柱打印*/
    for (int first = y + Underpan_A_Y_OFFSET - 2, i = 0; i < 10; i++, first--)
    {
        int aa = x + Underpan_A_X_OFFSET;
        cct_gotoxy(aa, first);
        if (a[i] != 0)
        {
            cout << a[i];
        }
        else
        {
            cout << "  ";
        }
    }
    /*b柱打印*/
    for (int first = y + Underpan_A_Y_OFFSET - 2, i = 0; i < 10; i++, first--)
    {

        int bb = x + Underpan_A_X_OFFSET + Underpan_Distance;
        cct_gotoxy(bb, first);
        if (b[i] != 0)
        {
            cout << b[i];
        }
        else
        {
            cout << "  ";
        }
    }
    /*c柱打印*/
    for (int first = y + Underpan_A_Y_OFFSET - 2, i = 0; i < 10; i++, first--)
    {

        int cc = x + Underpan_A_X_OFFSET + 2 * Underpan_Distance;
        cct_gotoxy(cc, first);
        if (c[i] != 0)
        {
            cout << c[i];
        }
        else
        {
            cout << "  ";
        }
    }
    cout << endl;
    cct_gotoxy(x, y);
    if (y == MenuItem4_Start_Y)
    {
        a3(1, m, n, p);
        speed(ttt,4);
    }
    else
    {
        a3(2, m, n, p);
    }
    
}
void a5()
{
    

    hdc_init(win_bgcolor, win_fgcolor, win_width, win_high);		//用(背景色，前景色，宽度，高度）初始化窗口
    hdc_cls();
    

    hdc_rectangle(HDC_Start_X+1, HDC_Start_Y, 23 * HDC_Base_Width, HDC_Base_High,0,1,2, HDC_COLOR[11]);
    Sleep(HDC_Init_Delay);
    hdc_rectangle(HDC_Start_X+ HDC_Underpan_Distance+ HDC_Base_Width*23, HDC_Start_Y, 23 * HDC_Base_Width, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[11]);
    Sleep(HDC_Init_Delay);
    hdc_rectangle(HDC_Start_X + HDC_Underpan_Distance*2 + HDC_Base_Width * 46, HDC_Start_Y, 23 * HDC_Base_Width, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[11]);
    Sleep(HDC_Init_Delay);
    hdc_rectangle(HDC_Start_X + 11 * HDC_Base_Width, HDC_Start_Y - 12 * HDC_Base_High, HDC_Base_Width, HDC_Base_High * 12, 0, 1, HDC_Step_Y, HDC_COLOR[11]);
    Sleep(HDC_Init_Delay);
    hdc_rectangle(HDC_Start_X + HDC_Base_Width * 23+ HDC_Underpan_Distance + 11 * HDC_Base_Width, HDC_Start_Y - 12 * HDC_Base_High, HDC_Base_Width, HDC_Base_High * 12, 0, 1, HDC_Step_Y, HDC_COLOR[11]);
    Sleep(HDC_Init_Delay);
    hdc_rectangle(HDC_Start_X + HDC_Base_Width * 46+ HDC_Underpan_Distance*2 + 11 * HDC_Base_Width, HDC_Start_Y - 12 * HDC_Base_High, HDC_Base_Width, HDC_Base_High * 12, 0, 1, HDC_Step_Y, HDC_COLOR[11]);
    Sleep(HDC_Init_Delay);
    Sleep(50); // 确保a5完全完成

}
void a6(char src)
{
    if (step == 0)
    {
        a5();
        int n = pointget(src);
        int m;
        int s = src - 65;

        for (m = 1; m < n + 1; m++)
        {
            hdc_rectangle(HDC_Start_X + HDC_Underpan_Distance * s + HDC_Base_Width * 23 * s+ HDC_Base_Width *(10-n+m), HDC_Start_Y - HDC_Base_High * m, (2*(n-m+1)+1) * HDC_Base_Width, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[n - m + 1]);
            Sleep(HDC_Init_Delay);
        }
    }

}
int pointget(char p)
{
    if (p == 65)
    {
        return topa;
    }
    if (p == 66)
    {
        return topb;
    }
    if (p == 67)
    {
        return topc;
    }
    return 0;
}
int panget(char p)
{
    
    if (p == 65)
    {
        
        return a[topa-1];
    }
    if (p == 66)
    {
        return b[topb-1];
    }
    if (p == 67)
    {
        return c[topc-1];
    }
    return 0;
}
void movepan(char src,char dst)/*ns代表第几个盘，ds代表要到哪个主子*/
{
    int s = src-65;
    int d = dst - 65;
    int tops = pointget(src);
    int topd = pointget(dst);
    int pan = panget(src);
    int x = HDC_Start_X + HDC_Underpan_Distance * s + HDC_Base_Width * 23 * s + HDC_Base_Width * (11-pan);
    int y = HDC_Start_Y - HDC_Base_High *(tops)-HDC_Step_Y;
    for (;y> HDC_Start_Y-13* HDC_Base_High- HDC_Step_Y;y=y- HDC_Step_Y)
    {

        hdc_rectangle(x, y, (2*pan+1) * HDC_Base_Width, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[pan]);
        
        hdc_rectangle(x, y + HDC_Base_High, (2 * pan + 3) * HDC_Base_Width, HDC_Step_Y, 0, 1, HDC_Step_Y, HDC_COLOR[0]);
        hdc_rectangle(x+ pan * HDC_Base_Width, y + HDC_Base_High, HDC_Base_Width, HDC_Step_Y, 0, 1, HDC_Step_Y, HDC_COLOR[11]);
        speed(ttt,8);
    }
    for (; y > HDC_Top_Y; y = y - HDC_Step_Y)
    {

        hdc_rectangle(x, y, (2 * pan + 1) * HDC_Base_Width, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[pan]);

        hdc_rectangle(x, y + HDC_Base_High, (2 * pan + 3) * HDC_Base_Width, HDC_Step_Y, 0, 1, HDC_Step_Y, HDC_COLOR[0]);
        
        speed(ttt,8);
    }
    hdc_rectangle(x, y + HDC_Base_High, (2 * pan + 1) * HDC_Base_Width, HDC_Step_Y, HDC_COLOR[0]);
    if (s < d)
    {
        for (; x < HDC_Start_X + HDC_Underpan_Distance * d + HDC_Base_Width * 23 * d+ HDC_Base_Width *11 - (pan) * HDC_Base_Width; x=x+ HDC_Step_X)
        {
            hdc_rectangle(x, y, (2 * pan + 1) * HDC_Base_Width, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[pan]);
            hdc_rectangle(x- HDC_Step_X, y, HDC_Step_X, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[0]);
            speed(ttt,8);
        }
        hdc_rectangle(x - HDC_Step_X, y, HDC_Step_X, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[0]);
    }
    else
    {
        for (; x > HDC_Start_X + HDC_Underpan_Distance * d + HDC_Base_Width * 23 * d + HDC_Base_Width * 11 -(pan)*HDC_Base_Width; x=x- HDC_Step_X)
        {
            hdc_rectangle(x, y, (2 * pan + 1) * HDC_Base_Width, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[pan]);
            hdc_rectangle(x+ (2 * pan + 1) * HDC_Base_Width, y, HDC_Step_X, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[0]);
            speed(ttt,8);
        }
        hdc_rectangle(x + (2 * pan + 1) * HDC_Base_Width, y, HDC_Step_X, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[0]);
    }
    
    for (; y < HDC_Start_Y-12* HDC_Base_High+ HDC_Step_Y; y = y + HDC_Step_Y)
    {

        hdc_rectangle(x, y, (2 * pan + 1) * HDC_Base_Width, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[pan]);
        hdc_rectangle(x, y - HDC_Step_Y, (2 * pan + 1) * HDC_Base_Width, HDC_Step_Y, 0, 1, HDC_Step_Y, HDC_COLOR[0]);
        speed(ttt,8);
    }
    
    for (; y < HDC_Start_Y- HDC_Base_High*(topd+1)+HDC_Step_Y; y = y + HDC_Step_Y)
    {
        hdc_rectangle(x, y, (2 * pan + 1) * HDC_Base_Width, HDC_Base_High, 0, 1, HDC_Step_Y, HDC_COLOR[pan]);
        hdc_rectangle(x, y - HDC_Step_Y, (2 * pan + 1) * HDC_Base_Width, HDC_Step_Y, 0, 1, HDC_Step_Y, HDC_COLOR[0]);
        hdc_rectangle(x + (pan)*HDC_Base_Width,y- HDC_Step_Y, HDC_Base_Width, HDC_Step_Y, 0, 1, HDC_Step_Y, HDC_COLOR[11]);
        speed(ttt,8);
    }
    
    
}
void a7(char src,char tmp,char dst)
{
    a6(src);

    int n = pointget(src);
    if (n % 2 == 1)
    {
        movepan(src, dst);
    }
    else
    {
        movepan(src, tmp);
    }

}
void a8( int n,char src, char tmp, char dst)
{
    if (step > 7)
    {
        ttt = 0;
    }
    hdc_set_pencolor(RGB(255, 255, 255));
    a4(n, src, dst, MenuItem8_Start_X, MenuItem8_Start_Y);
    if (step == 0)
    {
        a6(src);
    }
    movepan(src, dst);
    
    
    
}
void a9(int n,char src, char tmp, char dst)
{
    
    a4(n, src, dst, MenuItem9_Start_X, MenuItem9_Start_Y);
    a6(src);
    
    char ins, ind,t=0;
    for (; 1;)
    {
        int topd = pointget(dst);
        if (topd == n)
        {
            cct_gotoxy(MenuItem9_Start_X, MenuItem9_Start_Y + 2);
            cout << "游戏成功！！共" << n << "层" << endl;
            break;
        }

        cct_gotoxy(MenuItem9_Start_X, MenuItem9_Start_Y + 1);
        cout << "请输入移动的柱号(命令形式：AC=A顶端的盘子移动到C，Q=退出) ：";
        cin >> ins >> ind;

        
        
        if (ins == 81 || ins == 113)
        {
            cout << endl << "游戏停止！";
            break;
        }
        
        
        if (ins > 96)
            ins = ins - 32;
        if (ind > 96)
            ind = ind - 32;
        if (ins == 'A' && ind == 'B' || ins == 'B' && ind == 'A')
            t = 'C';
        if (ins == 'A' && ind == 'C' || ins == 'C' && ind == 'A')
            t = 'B';
        if (ins == 'B' && ind == 'C' || ins == 'C' && ind == 'B')
            t = 'A';
        
        
        int pans = panget(ins);
        int pand = panget(ind);
        if (pand>0&&pans > pand)
        {
            cout << "大盘压小盘，非法移动！" << endl;
            Sleep(1000);
            cct_gotoxy(MenuItem9_Start_X, MenuItem9_Start_Y + 2);
            cout << "                        ";
            continue;
        }
        
        movepan(ins, ind);
        moveprint(9, n, ins, t, ind);
        
        
        a4(n, ins, ind, MenuItem8_Start_X, MenuItem8_Start_Y);
        
        topd = pointget(dst);
        
    }
    return;
}
void speed(int t,int m)
{
    if (t == 0 && m == 8 && step > 7)
    {
         Sleep(0);
    }
    else if (t == 0)
    {
        for (; 1;)
        {
            char c;
            c = _getch();
            if (c == 13)
                break;
        }
    }
   
    else
    {
        Sleep(t);
    }
}






