/* 2453172 秦姝玥 计科 */
#include<iostream>
#include<iomanip>
#include "../include/cmd_console_tools.h"
#include"90-01-b2-pullze.h"


using namespace std;
const int da = 65;
const int xiao = 97;
/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
  
***************************************************************************/
/*a==1则有提示栏，b==1则有分割线,c==1则用图形打印*/
void a(int m,int n,int *g)
{
	int a, b, c;
	if (m == 'A')
	{
		a = 0;
		b = 1;
		AA(n, g, a, b,0);
	}
	if (m == 'B')
	{
		a = 1;
		b = 1;
		AA(n, g, a, b,0);
	}
	if (m == 'C')
	{
		a = 0;
		b = 1;
		y1(n, g);
	}
	if (m == 'D')
	{
		a = 0;
		b = 0;
		c = 1;
		AAA(n,g,a,b,0);
	}
	if (m == 'E')
	{
		a = 1;
		b = 0;
		c = 1;
		AAA(n, g, a, b, 0);
	}
	if (m == 'F')
	{
		a = 1;
		b = 0;
		c = 1;
		y2(n, g,b,0);
	}
	if (m == 'G')
	{
		a = 1;
		b = 0;
		c = 1;
		y2(n, g, 0, 1);
	}
	if (m == 'H')
	{
		a = 0;
		b = 1;
		c = 1;
		AAA(n, g, 0, 1, 0);
	}
	if (m == 'I')
	{
		a = 1;
		b = 1;
		c = 1;
		AAA(n, g, 1, 1, 0);
	}
	if (m == 'J')
	{
		a = 1;
		b = 1;
		c = 1;
		y2(n, g,1,0);
	}
	if (m == 'K')
	{
		a = 1;
		b = 1;
		c = 1;
		y2(n, g, 1, 1);
	}
	int x, y, xx, yy;
	cct_getconsoleborder(x, y, xx, yy);
	for (; 1;)
	{
		cct_gotoxy(0, 0);
		cct_showstr(0, y - 1, "游戏结束，请输入end结束：          ");
		char ee, nn, dd;
		cin >> ee >> nn >> dd;
		if (ee == 'E' || ee == 'e' && nn == 'N' || nn == 'n' && dd == 'D' || dd == 'd')
		{
			break;
		}
		cin.clear();
		cin.ignore(1025, '/n');
	}
	return;

}
void AA(int n, int *g, int a, int b, int yy)
{
	int hmax, lmax;
	hmax = hco(g, n);
	lmax = lco(g, n);
	int hstep = 1, lstep = 2;
	int x , y;
	cct_getxy(x, y);
	/*竖线打印*/
	cct_gotoxy((2 * hmax + 2) * a + x, a * (lmax + 1) + y);
	lprint(n * hstep + (n / 5-1) * b+3,0);
	cct_gotoxy((2 * hmax + 2) * a + 2 + x, a * (lmax + 1) + y);
	lprint(n * hstep + (n / 5-1) * b+3,0);
	for (int i = 0; i < n / 5+1; i++)
	{
		cct_gotoxy(x + (2 * hmax+2) * a + 2 + 6*lstep * i, y);
		lprint( (lmax+1) * a + n * hstep + (n / 5 - 1) * b + 3,0);
	}
	/*横线打印*/
	for (int j = 0; j < 1+a; j++)
	{
		cct_gotoxy(x, y);
		fprint();
		x++;
		cct_gotoxy(x, y);
		hprint((2 * hmax + 2) * a + 1,0);
		fprint();
		cct_getxy(x, y);
		for (int i = 0; i < n / 5; i++)
		{
			cct_gotoxy(x, y);
			hprint(5 * lstep + 1,0);
			fprint();
			x = x + 5 * lstep + 2;
		}
		y = y + (lmax + 1) * a;
		x = 0;
	}
	if (a == 1)
	{
		x = (2 * hmax+6) * a;
		y = y - (lmax+1)*a-lmax;
		cct_gotoxy(x, y);
		lcount1(g, n, b);
	}
	x = (2 * hmax+2) * a + 4;
	y++;
	if (a == 1)
	{
		y = y + lmax;
	}
	cct_gotoxy(x, y);
	cprint(n, b,0,hstep,lstep);
	x = 0;
	y = y + 1;
	cct_gotoxy(x, y);
	for (int j = 0; j < n / 5 + 1; j++)
	{
		cct_gotoxy(x, y);
		hprint(a * (2 * hmax+2),0);
		fprint();
		hprint(1,0);
		fprint();
		x = x + a * 2 * hmax + 1 + 2 * a + 2;
		for (int i = 0; i < n / 5; i++)
		{
			cct_gotoxy(x, y);
			hprint(5 * lstep + 1 * b,0);
			fprint();
			x = x + 5 * lstep + 2 * b;
		}
		x = 0;
		y = y + 6 * b;
	}
	if (a == 1)
	{
		y = y - n - (n / 5 - 1) - 6;
		cct_gotoxy(0,  y);
		hcount1(g, n, b);
	}
	if (yy == 0)
	{
		x = 0; y = 2;
		cct_gotoxy((2 * hmax + 2) * a + 4, y + (lmax+1) * a + 2);
		qprint1(n, g, b, hstep, lstep);
	}
	else
	{
	}
}
void AAA(int n, int* g, int a, int b, int yy)
{
	cct_cls();
	
	if (b == 0)
	{
		cct_setconsoleborder(75, 75, 400, 400);
		cct_setfontsize("仿宋", 28);
	}//Truetype字体只需要给出一个参数高度即可
	if (b == 1)
	{
		cct_setconsoleborder(15*n, 12*n,35*n,20*n);
		cct_setfontsize("仿宋", 150/n);
	}//Truetype字体只需要给出一个参数高度即可
	int hmax, lmax;
	hmax = hco(g, n);
	lmax = lco(g, n);
	char g1[] = "╔";
	char g2[] = "╚";
	char g3[] = "╗"; 
	char g4[] = "╝"; 
	char g5[] = "═"; 
	char g6[] = "║";
	char f1[] = "╦";
	char f2[] = "╩";
	char f3[] = "╠";
	char f4[] = "╣";
	char f5[] = "╬";
	
	int hstep=0, lstep=0;
	if (b == 1)
	{
		lstep = 3;
		hstep = 3;
	}
	if (b == 0)
	{

		lstep = 1;
		hstep = 1;
	}
	int x = 4, y = 4;
	if (a == 1)
	{
		x = 6 + 2 * hmax;
		y = y;
		cct_showstr(x, y, g1, 15, 0);
		x = x + 2;
		for (int i = 0; i < n* lstep + b * (n-1) ; i++)
		{
			cct_showstr(x, y, g5, 15, 0);
			x = x + 2;
		}
		cct_showstr(x, y, g3, 15, 0);
		for (int j = 0; j < lmax; j++)
		{
			y++;
			x = 6 + 2 * hmax;
			cct_showstr(x, y, g6, 15, 0);
			x = x + 2;
			for (int i = 0; i < n * lstep + b * (n - 1); i++)
			{
				cct_showstr(x, y, "  ", 15, 0);
				x = x + 2;
			}
			cct_showstr(x, y, g6, 15, 0);
		}
		y++;
		x = 6 + 2 * hmax;
		cct_showstr(x, y, f3, 15, 0);
		x = x + 2;
		for (int i = 0; i < n * lstep + b * (n - 1); i++)
		{
			cct_showstr(x, y, g5, 15, 0);
			x = x + 2;
		}
		cct_showstr(x, y, f4, 15, 0);
		for (int j = 0; j < 1; j++)
		{
			y++;
			x = 6 + 2 * hmax;
			cct_showstr(x, y, g6, 15, 0);
			x = x + 2;
			for (int i = 0; i < n * lstep + b * (n - 1); i++)
			{
				cct_showstr(x, y, "  ", 15, 0);
				x = x + 2;
			}
			cct_showstr(x, y, g6, 15, 0);
		}
		y++;
		if (a == 1)
		{
			x = 6 + 2 * hmax+1+b*2;
			y = y - 2 - lmax;
			cct_gotoxy(x, y);
			lcount2(g, n, b, lstep);
		}
		y = y + 2 + lmax;

		x = 0;
		cct_showstr(x, y, g1, 15, 0);
		x = x + 2;
		for (int i = 0; i < hmax; i++)
		{
			cct_showstr(x, y, g5, 15, 0);
			x = x + 2;
		}
		cct_showstr(x, y, f1, 15, 0);
		x = x + 2;
		cct_showstr(x, y, g5, 15, 0);
		y++;

		for (int j = 0; j < n * hstep+ b * (n - 1); j++)
		{
			x = 0;
			cct_showstr(x, y, g6, 15, 0);
			x = x + 2;
			for (int i = 0; i < hmax; i++)
			{
				cct_showstr(x, y, "  ", 15, 0);
				x = x + 2;
			}
			cct_showstr(x, y, g6, 15, 0);
			x = x + 2;
			cct_showstr(x, y, "  ", 15, 0);
			y++;
		}
		x = 0;
		cct_showstr(x, y, g2, 15, 0);
		x = x + 2;
		for (int i = 0; i < hmax; i++)
		{
			cct_showstr(x, y, g5, 15, 0);
			x = x + 2;
		}
		cct_showstr(x, y, f2, 15, 0);
		x = x + 2;
		cct_showstr(x, y, g5, 15, 0);
		y++;
		x = 2;
		y = y - 1 - n*hstep- b * (n - 2);
		cct_gotoxy(x, y);
		hcount2(g, n, b, hstep);
		
		x = 6 + 2 * hmax;
		y = y - 1 - b;
	}
	
	if (a == 0)
	{
		cct_showstr(x, y, g1, 15, 0);
	}
	if (a == 1)
	{
		cct_showstr(x, y, f5, 15, 0);
	}
	x = x + 2;
	for (int i = 0; i < n ; i++)
	{
		for (int j = 0; j < lstep; j++)
		{
			cct_showstr(x, y, g5, 15, 0);
			x = x + 2;
		}
		if (b == 1)
		{
			cct_showstr(x, y, f1, 15, 0);
			x = x + 2;
		}
	}
	if (b == 1)
	{
		x = x - 2;
	}
	if (a == 0)
	{
		cct_showstr(x, y, g3, 15, 0);
	}
	if (a == 1)
	{
		cct_showstr(x, y, f4, 15, 0);
	}
	if (b == 1)
	{
		x = x + 2;
	}
	
	y++;
	x = x - n * lstep*2 - 2 * b * n-2;
	
	for (int f = 0; f < n; f++)
	{
		for (int t = 0; t < hstep; t++)
		{
			cct_showstr(x, y, g6, 15, 0);
			x = x + 2;
			for (int i = 0; i < n; i++)
			{
				
				for (int j = 0; j < lstep; j++)
				{
					cct_showstr(x, y, "  ", 15, 0);
					x = x + 2;
				}
				if (b == 1)
				{
					cct_showstr(x, y, g6, 15, 0);
					x = x + 2;
				}
			}
			if (b == 0)
			{
				cct_showstr(x, y, g6, 15, 0);
			}
			y++;
			x = x - n * lstep*2 - 2 * b * n-2;
		}
		if (b == 1)
		{
			cct_showstr(x, y, f3, 15, 0);
			x = x + 2;
			for (int i = 0; i < n; i++)
			{
				for (int j = 0; j < lstep; j++)
				{
					cct_showstr(x, y, g5, 15, 0);
					x = x + 2;
				}
				if (b == 1)
				{
					cct_showstr(x, y, f5, 15, 0);
					x = x + 2;
				}
			}
			cct_showstr(x-2, y, f4, 15, 0);
			
			y++;
			x = x - n * lstep * 2 - 2 * b * n - 2;
		}

	}
	if (b == 1)
	{
		y--;
	}
	if (a == 0)
	{
		cct_showstr(x, y, g2, 15, 0);
	}
	if (a == 1)
	{
		cct_showstr(x, y, f2, 15, 0);
	}
	x = x + 2;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < lstep; j++)
		{
			cct_showstr(x, y, g5, 15, 0);
			x = x + 2;
		}
		if (b == 1)
		{
			cct_showstr(x, y, f2, 15, 0);
			x = x + 2;
		}
	}
	if (b == 1)
	{
		x = x - 2;
	}
	cct_showstr(x, y, g4, 15, 0);

	x = 4;
	y = 4;
	cct_gotoxy((2 * hmax + 2)* a + 4+2, y + (lmax+1+2) * a -1);
	cprint(n, b, 1, hstep, lstep*2);
	
	if (yy == 0)
	{
		cct_gotoxy((2 * hmax + 2) * a + 4+2, y + (lmax+3) * a + 1);
		qprint2(n, g,b);
	}
}
int hco(int* g, int n)
{

	int a[15][15] = { 0 };
	int t = 0;
	int x, y;
	cct_getxy(x, y);
	int z = 0;
	for (int i = 0; i < n; i++)
	{
		z = 0;
		for (int j = 0; j < n; j++)
		{
			if (g[i * 15 + j] == 1)
				t++;
			if (g[i * 15 + j] == 0 && t != 0)
			{
				a[i][z] = t;
				z++;
				t = 0;
			}
		}
		if (t != 0)
		{
			a[i][z] = t;
			t = 0;
		}
		t = 0;
	}
	t = 0;
	int b[15] = { 0 };
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (a[i][j] != 0)
				t++;

		}
		b[i] = t;
		t = 0;
	}
	int c = b[0];
	for (int i = 0; i < n; i++)
	{
		if (c < b[i])
			c = b[i];
	}
	return c;
}
int lco(int* g, int n)
{
	
	int a[15][15] = { 0 };
	int t = 0;
	int x, y;
	cct_getxy(x, y);
	int z = 0;
	for (int i = 0; i < n; i++)
	{
		z = 0;
		for (int j = 0; j < n; j++)
		{
			if (g[j * 15 + i] == 1)
				t++;
			if (g[j * 15 + i] == 0 && t != 0)
			{
				a[i][z] = t;
				z++;
				t = 0;
			}
		}
		if (t != 0)
		{
			a[i][z] = t;
			t = 0;
		}
		t = 0;
	}
	t = 0;
	int b[15] = { 0 };
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (a[i][j] != 0)
				t++;

		}
		b[i] = t;
		t = 0;
	}
	int c = b[0];
	for (int i = 0; i < n; i++)
	{
		if (c < b[i])
			c = b[i];
	}
	
	return c;
}
void hcount1(int* g, int n,int bb)
{
	int lmax;
	lmax = lco(g, n);
	int a[15][15] = { 0 };
	int t = 0;
	int x, y;
	cct_getxy(x, y);
	int z = 0;
	for (int i = 0; i < n; i++)
	{
		z = 0;
		for (int j = 0; j < n; j++)
		{
			if (g[i * 15 + j] == 1)
				t++;
			if (g[i * 15 + j] == 0 && t != 0)
			{
				a[i][z] = t;
				z++;
				t = 0;
			}
		}
		if (t != 0)
		{
			a[i][z] = t;
			t = 0;
		}
		t = 0;
	}
	t = 0;
	int b[15] = { 0 };
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (a[i][j] != 0)
				t++;

		}
		b[i] = t;
		t = 0;
	}
	int c = b[0];
	for (int i = 0; i < n; i++)
	{
		if (c < b[i])
			c = b[i];
	}
	
	cct_getxy(x, y);
	t = 0;
	for (int i = 0; i < n; i++)
	{
		
		if (t % 5 == 0 && t != 0&&bb==1)
		{
			y = y+1;
			t = 0;
		}
		for (int j = 0; j < c - b[i]; j++)
		{
			cct_gotoxy(x, y);
			cout << "  ";
			x = x + 2;
		}
		for (int j = 0; j < b[i]; j++)
		{
			cct_gotoxy(x, y);
			cout << " "<<a[i][j];
			x = x + 2;
		}
		t++;
		y++;
		x = 0;
	}
		
	
	
}
void hcount2(int* g, int n, int bb, int hstep)
{
	int lmax;
	lmax = lco(g, n);
	int a[15][15] = { 0 };
	int t = 0;
	int x, y;
	cct_getxy(x, y);
	int z = 0;
	for (int i = 0; i < n; i++)
	{
		z = 0;
		for (int j = 0; j < n; j++)
		{
			if (g[i * 15 + j] == 1)
				t++;
			if (g[i * 15 + j] == 0 && t != 0)
			{
				a[i][z] = t;
				z++;
				t = 0;
			}
		}
		if (t != 0)
		{
			a[i][z] = t;
			t = 0;
		}
		t = 0;
	}
	t = 0;
	int b[15] = { 0 };
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (a[i][j] != 0)
				t++;

		}
		b[i] = t;
		t = 0;
	}
	int c = b[0];
	for (int i = 0; i < n; i++)
	{
		if (c < b[i])
			c = b[i];
	}
	
	cct_getxy(x, y);
	
	for (int i = 0; i < n; i++)
	{
		
		for (int j = 0; j < c - b[i]; j++)
		{
			
			cct_showstr(x, y, " ", 15, 0);
			x = x +  2;
		}
		for (int j = 0; j < b[i]; j++)
		{
			
			cct_showint(x, y, a[i][j], 15, 0);
			x = x + 2;
		}
		t++;
		y = y + hstep*bb+1;
		x = 2;
	}



}
void lcount1(int *g, int n, int bb)
{
	int lmax;
	lmax = lco(g, n);
	int a[15][15] = { 0 };
	int t = 0;
	int x, y;
	cct_getxy(x, y);
	int z = 0;
	for (int i = 0; i < n; i++)
	{
		z = 0;
		for (int j = 0; j < n; j++)
		{
			if (g[j * 15 + i] == 1)
				t++;
			if (g[j * 15 + i] == 0 && t != 0)
			{
				a[i][z] = t;
				z++;
				t = 0;
			}
		}
		if (t != 0)
		{
			a[i][z] = t;
			t = 0;
		}
		t = 0;
	}
	t = 0;
	int b[15] = { 0 };
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (a[i][j] != 0)
				t++;

		}
		b[i] = t;
		t = 0;
	}
	int c = b[0];
	for (int i = 0; i < n; i++)
	{
		if (c < b[i])
			c = b[i];
	}
	cct_getxy(x, y);
	t = 0;
	for (int i = 0; i < n; i++)
	{
		
		if (t % 5 == 0 && t != 0 && bb == 1)
		{
			x = x  + 2;
			t = 0;
		}
		for (int j = 0; j < c - b[i]; j++)
		{
			cct_gotoxy(x, y);
			cout << "  ";
			y++;
		}
		for (int j = 0; j < b[i]; j++)
		{
			cct_gotoxy(x, y);
			cout << a[i][j];
			y++;
		}
		t++;
		y = y-lmax;
		x = x + 2;
	}
		
	
}
void lcount2(int* g, int n, int bb, int lstep) 
{
	int lmax;
	lmax = lco(g, n);
	int a[15][15] = { 0 };
	int t = 0;
	int x, y;
	cct_getxy(x, y);
	int z = 0;
	for (int i = 0; i < n; i++)
	{
		z = 0;
		for (int j = 0; j < n; j++)
		{
			if (g[j * 15 + i] == 1)
				t++;
			if (g[j * 15 + i] == 0 && t != 0)
			{
				a[i][z] = t;
				z++;
				t = 0;
			}
		}
		if (t != 0)
		{
			a[i][z] = t;
			t = 0;
		}
		t = 0;
	}
	t = 0;
	int b[15] = { 0 };
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (a[i][j] != 0)
				t++;

		}
		b[i] = t;
		t = 0;
	}
	int c = b[0];
	for (int i = 0; i < n; i++)
	{
		if (c < b[i])
			c = b[i];
	}
	cct_getxy(x, y);
	x++;
	for (int i = 0; i < n; i++)
	{
		int t = 0;
		if (t % 5 == 0 && t != 0 && bb == 1)
		{
			x = x + lstep*2 + 1;
			t = 0;
		}
		for (int j = 0; j < c - b[i]; j++)
		{
			
			cct_showstr(x, y, "  ",15, 0);
			y++;
		}
		for (int j = 0; j < b[i]; j++)
		{
			cct_showint(x, y, a[i][j], 15, 0);
			y++;
		}
		t++;
		y = y - lmax;
		x=x+lstep*2+2*bb;
	}


}
int matix()
{
	int n;
	for (; 1;)
	{
		cout << "请输入区域大小(5/10/15) ：";
		cin >> n;
		if (n == 5 || n == 10 || n == 15)
		{
			break;
		}
	}
	return n;
}
void ini(int *g)
{
	srand((unsigned int)(time(0)));
	int b = rand() % 20;
	for (int i = 0; i < b;)
	{
		int x = rand() % 5;
		int y = rand() % 5;
		if (*(g + x * 15 + y) == 0)
		{
			*(g + x * 15 + y) = 1;
			i++;
		}
	}
	int a = rand() % 16*9;
	for (int i = 0; i < a;)
	{
		int x = rand() % 15;
		int y = rand() % 15;
		if (*(g + x * 15 + y) == 0)
		{
			*(g + x * 15 + y) = 1;
			i++;
		}
	}
}
void hprint(int c,int cc)
{
	int x, y;
	cct_getxy(x, y);
	char h[] = "-";
	char h2[] = "═";
	for (int i = 0; i < c; i++)
	{
		if (cc == 0)
		{
			cct_showstr(x, y, h, 0, 7, 1, -1);
			x++;
		}
		if (cc == 1)
		{
			cct_showstr(x, y, h, 15, 0, 1, -1);
			x=x+2;
			i++;
		}
	}
}
void lprint(int c,int cc)
{
	int x, y;
	cct_getxy(x, y);
	char l[] = "|";
	char l2[] = "║";
	for (int i = 0; i < c; i++)
	{
		if (cc == 0)
		{
			cct_showstr(x, y, l, 0, 7, 1, -1);
			y++;
		}
		if (cc == 1)
		{
			cct_showstr(x, y, l, 0, 15, 0, -1);
			y++;
		}
	}
}
void cprint(int n,int b,int c,int hstep,int lstep)
{
	int x, y;
	int t = 0;
	cct_getxy(x, y);
	if (b == 1 && c == 1)
	{
		x = x + 2;
	}
	for (int i = 0; i < n; i++)
	{
		
		if (t % 5 == 0 && t != 0&&b==1&&c==0)
		{
			x = x +lstep;
			t = 0;
		}
		if (c == 0)
		{
			cct_showch(x, y, xiao + i, 0, 7);
			x++;
			cct_showch(x, y, ' ', 0, 7);
			x++;
		}
		if (c == 1)
		{
			cct_showch(x, y, xiao + i, 15, 0);
			x++;
			cct_showch(x, y, ' ', 15, 0);
			x++;
		}
		x = x + b * c*(lstep);
		t++;
	}
	if (c == 0)
	{
		x = x - (lstep * b * c + 2) * n -n/5*2-1;
	}
	else
	{
		x = x - (lstep * b * c + 2) * n - lstep - 1 + 2 * b * c;
	}
	
	y++;
	y++;
	if (b == 1&&c==1)
	{
		y++;
	}
	cct_gotoxy(x, y);
	t = 0;
	for (int i = 0; i < n; i++)
	{
		
		if (t % 5 == 0 && t != 0&&c==0&&b==1)
		{
			y = y + hstep;
			t = 0;
		}
		cct_gotoxy(x, y);
		if (c == 0)
		{
			cct_showch(x, y, da + i, 0, 7);
			y++;
		}
		if (c == 1)
		{
			cct_showch(x, y, da + i, 15, 0);
			y = y + hstep+b;
		}
			
		
		t++;
	}
}
void qprint1(int n,int *g, int b, int hstep, int lstep)
{
	int x, y;
	int t = 0;
	int r = 0;
	cct_getxy(x, y);
	for (int i = 0; i < n; i++)
	{
		if (r % 5 == 0 && r != 0)
		{
			y++;
			r = 0;
		}
		for (int j = 0; j < n; j++)
		{
			
			if (t % 5 == 0 && t!= 0)
			{
				x++;
				x++;
				t = 0;
			}
			if (g[i*15+j] != 0)
			{
				cct_showstr(x, y, "0");
				x = x + 2;
			}
			else
			{
				x =x + 2;
			}
			t++;
		}
		y++;
		x = x - n * lstep-(n/5-1)*2-2;
		r++;
	}
}
void qprint2(int n, int* g, int b)
{
	int lstep = 0, hstep = 0;
	if (b == 1)
	{
		lstep = 6;
		hstep = 3;
	}
	if (b == 0)
	{

		lstep = 2;
		hstep = 1;
	}
	int x, y;
	cct_getxy(x, y);
	int t = 0, r = 0;
	for (int i = 0; i < n; i++)
	{
		
		for (int j = 0; j < n; j++)
		{

			if (*(g + i * 15 + j) != 0)
			{
				if (b == 0)
				{
					cct_showstr(x, y, "〇", 9, 0);
					x = x + 2;
				}
				if (b == 1)
				{
					cct_showstr(x, y, "╔═╗", 9, 0);
					cct_showstr(x, y + 1, "║〇║", 9, 0);
					cct_showstr(x, y + 2, "╚═╝", 9, 0);
					x = x + lstep + 2;
				}
			}
			else
			{
				x = x + lstep  * b + 2;
			}
			t++;
		}
		y = y + hstep + b;
		x = x - (lstep + 2 * b ) * (n) ;
		r++;
	}
	
}
void fprint()
{
	cout << "+";
}
void y1(int n,int* g)
{
	cct_setconsoleborder(80, 75, 80, 2500000);
	int hmax, lmax;
	hmax = hco(g, n);
	lmax = lco(g, n);
	int x, y;
	AA(n, g, 1, 1, 1);
	cct_getxy(x, y);
	int i = 0;
	int a[225] = { 0 };
	int r = 0;
	for (; 1;)
	{
		
		cout << endl << endl<<endl;
		cout << "命令形式：Aa = 等价于图形游戏中鼠标左键选择Aa位(区分大小写)" << endl;
		cout << "               不需要支持图形界面的右键打叉，再次输入Aa相当于清除" << endl;

		cout << "          X / x = 退出(新行仅有X / x，不分大小写)" << endl;
		cout << "          Y / y = 提交(新行仅有Y / y，不分大小写)" << endl;
		cout << "          Z / z = 作弊(新行仅有Z / z，不分大小写)" << endl;
		cout << "          Ctrl + c 强制退出" << endl;
		cout << "请输入 :";
		y = y + 8;
		char h, l;
		cin >> h;
		
		if (h == 'X' || h == 'x')
		{
			return;
		}
		else if (h == 'Y' || h == 'y')
		{
			int j=-1, f = 0;
			j= judgee(g, a, n, &f);
			if (j == 1)
			{
				cout << "游戏成功！";
				return;
			}
			if(j==0)
			{
				char dd = f / 15 + da;
				char xx = f % 15 + xiao;
				cout << "提交失败,第一个错误在" << dd << "行" << xx << "列" << endl;
				continue;
			}
		}
		
		else if (h == 'Z' || h == 'z')
		{
			if (r == 1)
			{
				r = 0;
			}
			else
			{
				r = 1;
			}
		}
		else
		{
			cin >> l;
			
			if (h - da > n || h - da<0 || l - xiao>n || l - xiao < 0)
			{
				cout << "输入错误" << endl;
				cin.clear();
				cin.ignore(1026, '\n');
				y = y + 2;
				continue;
			}
			if (a[15 * (h - da) + l - xiao] == 0)
			{
				a[15 * (h - da) + l - xiao] = 1;
			}
			else if (a[15 * (h - da) + l - xiao] == 1)
			{
				a[15 * (h - da) + l - xiao] = 0;
			}
		}
		y = y + lmax;
		
		
		AA(n, g, 1, 1, 1);
		cct_getxy(x, y);
		cct_gotoxy((2 * hmax + 2) + 4, y - (n+n/5-2));
		if (r == 0)
		{
			qprint1(n, a, 1, 1, 2);
		}
		else
		{
			cheat1(n, g, a);
		}
		cct_gotoxy((2 * hmax + 2) + 4, y +2);
	}

}
void y2(int n, int* g, int b, int yy)
{
	int hstep=0, lstep=0;
	cct_cls();
	cct_setconsoleborder(75, 75, 400, 400);

	cct_setfontsize("仿宋", 28);
	if (b == 1)
	{
		lstep = 8;
		hstep = 4;
		AAA(n, g, 1, b, 1);
	}
	if (b == 0)
	{
		lstep = 2;
		hstep = 1;
		AAA(n, g, 1, b, 1);
	}
	int x, y;
	cct_getxy(x, y);
	cct_gotoxy(x+3, y+3);
	int r = 0;
	if (1) {
		int X = 0, Y = 0;
		int ret, maction;
		int keycode1, keycode2;
		int loop = 1;
		 //Truetype字体只需要给出一个参数高度即可
		
		cct_enable_mouse();
		/* 打印初始光标位置[0,0] */
		cct_setcursor(CCT_CURSOR_INVISIBLE);	//关闭光标
		int a[225] = { 0 };
		while (loop) {
			/* 读鼠标/键盘，返回值为下述操作中的某一种, 当前鼠标位置在<X,Y>处 */
			ret = cct_read_keyboard_and_mouse(X, Y, maction, keycode1, keycode2);
			int hmax, lmax;
			hmax = hco(g, n);
			lmax = lco(g, n);
			if (yy == 1)
			{
				cct_showstr(0, 0, "左键选〇 / 右键选×, Y / y提交, Z / z作弊, Q / q结束");
			}
			if (yy == 0)
			{
				cct_showstr(0, 0, "测试键盘/鼠标左键/右键，按回车退出");
			}
			if (ret == CCT_MOUSE_EVENT) {
				/* 转到第7行进行打印 */
				int d = 0;

				switch (maction)
				{
				case MOUSE_ONLY_MOVED:

					if (Y < 4 + lmax + 4 || Y>4 + lmax + 4 + n*hstep - 1 ||
						X < 1 + 2 * hmax + 2 + 5 || X > 1 + 2 * hmax + 7 + n*lstep-1)
					{
						cct_gotoxy(0, 1);
						cct_showstr(0, 1, "[位置非法]                    ");
					}
					else
					{
						for (int i = 0; i < n; i++)
						{
							if (Y >= 4 + lmax + 4 + hstep * i && Y <= 4 + lmax + 4 + hstep + hstep*i)
							{
								cct_showstr(0, 1, "[当前位置]");
								cct_gotoxy(11, 1);
								cct_showch(11, 1, da + i);
								cct_showstr(13, 1, "行");
							}

						}
						for (int i = 0; i < n; i++)
						{
							if (X >= 1 + 2 * hmax + 7 + i * lstep && X <= 1 + 2 * hmax + 7 + lstep + i * lstep)
							{
								cct_showstr(0, 1, "[当前位置]");
								cct_showch(15, 1, xiao + i);
								cct_showstr(17, 1, "列             ");
								
							}

						}
					}
					break;
				case MOUSE_LEFT_BUTTON_CLICK:
					cct_showstr(0, 1, "[按下左键]");
					int i, j;
					i = (Y - (4 + lmax + 4))/hstep;
					j = (X - (1 + 2 * hmax + 7-b)) / lstep;
					int k, h;
					k = (Y - (4 + lmax + 4))%hstep;
					h = (X - (1 + 2 * hmax + 7-b)) % lstep;
					if (yy == 1 && Y >= 4 + lmax + 4 && Y<=4 + lmax + 4 + n*hstep - 1 &&
						X >= 1 + 2 * hmax + 2 + 5 && X <= 1 + 2 * hmax + 7 + n*lstep  - 1)
					{
						if (r == 0)
						{
							if (a[i * 15 + j] == 0|| a[i * 15 + j] == 2)
							{
								a[i * 15 + j] = 1;
								cq("〇", 9,b, X - h, Y - k);
								
								
							}
							else
							{
								a[i * 15 + j] = 0;
								cq("  ", 15, b, X - h, Y - k);
							}
						}
						else
						{
							if (*(g + i * 15 + j) == 1 && a[i * 15 + j] != 0)
							{
								a[i * 15 + j] = 0;
								
								cq("〇", 14, b, X - h, Y - k);
	
							}
							else if (*(g + i * 15 + j) == 1 && a[i * 15 + j] == 0)
							{
								a[i * 15 + j] = 1;
								
								cq("〇", 9, b, X - h, Y - k);
							}
							if (*(g + i * 15 + j) == 0 && a[i * 15 + j] !=1)
							{
								a[i * 15 + j] = 1;
								
								cq("〇", 4, b, X - h, Y - k);
							}
							else if (*(g + i * 15 + j) == 0 && a[i * 15 + j] ==1)
							{
								a[i * 15 + j] = 0;
								cq("  ", 15, b, X - h, Y - k);
							}
						}
					}
					break;
				case MOUSE_RIGHT_BUTTON_CLICK:

					i = (Y - (4 + lmax + 4))/hstep;
					j = (X - (1 + 2 * hmax + 7-b)) / lstep;
					k = (Y - (4 + lmax + 4))%hstep;
					h = (X - (1 + 2 * hmax + 7-b)) % lstep;
					cct_showstr(0, 1, "[按下右键]");

					if (yy == 1 && Y >= 4 + lmax + 4 && Y <= 4 + lmax + 4 + n * hstep - 1 &&
						X >= 1 + 2 * hmax + 2 + 5 && X <= 1 + 2 * hmax + 7 + n * lstep - 1)
					{
						if (r == 0)
						{
							if (a[i * 15 + j] == 0|| a[i * 15 + j] == 1)
							{
								a[i * 15 + j] = 2;
								
								cq("×", 4, b, X - h, Y - k);
							}
							else 
							{
								a[i * 15 + j] = 0;
								
								cq("  ", 15, b, X - h, Y - k);
							}
						}
						else
						{
							if (*(g + i * 15 + j) == 1 && a[i * 15 + j] != 2)
							{
								a[i * 15 + j] = 2;
								
								cq("×", 9, b, X - h, Y - k);
							}
							else if (*(g + i * 15 + j) == 1 && a[i * 15 + j] == 2)
							{
								a[i * 15 + j] = 0;
								
								cq("〇", 14, b, X - h, Y - k);
							}
							if (*(g + i * 15 + j) == 0 && a[i * 15 + j] == 2)
							{
								a[i * 15 + j] = 0;
								
								cq("  ", 15, b, X - h, Y - k);
							}
							else if (*(g + i * 15 + j) == 0 && a[i * 15 + j] != 2)
							{
								a[i * 15 + j] = 2;
								
								cq("×", 4, b, X - h, Y - k);
							}
						}
					}
					break;
				case MOUSE_NO_ACTION:
				default:

					cct_showstr(0, 1, "[其它操作]");

					break;
				}
			}
			if (ret == CCT_KEYBOARD_EVENT) {
				int hmax, lmax;
				hmax = hco(g, n);
				lmax = lco(g, n);
				cct_gotoxy(0, 1);
				cct_showstr(0, 1, "[当前按键] : ");

				switch (keycode1) {
				case 13:
					if (yy == 0)
						return;
				case 27:	//ESC键
					loop = 0;
					cct_showstr(15, 1, "ESC       ");
					break;
				case 32:	//SPACE键
					loop = 0;
					cct_showstr(15, 1, "SPACE     ");
					break;
				case 'Y':
				case 'y':
					if (yy == 1)
					{
						int f;
						int o = judgee(g, a, n, &f);
						if (o == 1)
						{
							cct_showstr(0, 2, "游戏成功！ ");
							return;
						}
						else
						{
							int u = 1;
							for (int e = 0; e < n; e++)
							{
								for (int f = 0; f < n; f++)
								{
									if (a[e * 15 + f] != *(g + e * 15 + f))
									{
										cct_gotoxy(0, 2);
										cout << "提交失败," << char(da + e) << "行" << char(xiao + f) << "列错误";
										u = 0;
										break;
									}
								}
								if (u == 0)
									break;
							}
						}
					}
					
					break;
				case 'Z':
				case 'z':
					if (yy == 1)
					{
						if (r == 0)
						{
							cct_gotoxy((2 * hmax + 2) * 1 + 4 + 2, 4 + (lmax + 3) * 1 + 1);
							cheat2(n, g, a, b, r);
							r = 1;

						}
						else
						{
							cct_gotoxy((2 * hmax + 2) * 1 + 4 + 2, 4 + (lmax + 3) * 1 + 1);
							cheat2(n, g, a, b, r);
							r = 0;
						}
					}
					
					break;
				case 81:
				case 113:
					if (yy == 1)
					{
						return;
					}
				case 224:
					switch (keycode2) {
					case KB_ARROW_UP:
						cout << "上箭头    ";
						break;
					case KB_ARROW_DOWN:
						cout << "下箭头    ";
						break;
					case KB_ARROW_LEFT:
						cout << "左箭头    ";
						break;
					case KB_ARROW_RIGHT:
						cout << "右箭头    ";
						break;
					}
					break;
				default:	//其他键直接打印ASCII值
					if (keycode2)
						cout << "Keycode=" << keycode1 << '/' << keycode2 << endl;
					else
						cout << "Keycode=" << keycode1 << endl;
					break;
				}//end of swicth(keycode1)
			}
		
		
		}//end of else if(ret == CCT_KEYBOARD_EVENT）	
			
	} //end of while(1)

		cct_disable_mouse();	//禁用鼠标
		cct_setcursor(CCT_CURSOR_VISIBLE_NORMAL);	//打开光标
}
void cheat1(int n, int* g, int* a)
{
	int x, y;
	cct_getxy(x, y);
	int t = 0;
	int z = 0;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (z % 5 == 0 && z != 0)
			{
				y++;
				z = 0;
			}
			if (t % 5 == 0 && t != 0)
			{
				cct_gotoxy(x + 2, y);
				x = x + 2;
				t = 0;
			}
			if (*(g + i * 15 + j) ==1&& *(a + i * 15 + j) == 1)
			{
				
				cct_showstr(x, y, "0",14,0);
				cct_showstr(x+1, y, " ");
				
			}
			if (*(g + i * 15 + j) == 1 && *(a + i * 15 + j) == 0)
			{
				
				cct_showstr(x, y, "0");
				cct_showstr(x+1, y, " ");
				
			}
			if (*(g + i * 15 + j) == 0 && *(a + i * 15 + j) == 1)
			{
				
				cct_showstr(x, y, "X", 14, 0);
				cct_showstr(x+1, y, " ");
				
			}
			x = x + 2;
			
			t++;
		}
		y++;
		x = x - n * 2 - (n / 5 - 1) * 2 - 2;
		z++;

	}
}
void cq(const char* str, int colo,int b,int x,int y)
{
	int lstep, hstep;
	if (b == 1)
	{
		lstep = 3;
		hstep = 3;
	}
	if (b == 0)
	{

		lstep = 1;
		hstep = 1;
	}
	if (b == 0)
	{
		cct_showstr(x, y, str, colo, 0);
		x = x + 2;
	}
	if (b == 1)
	{
		x++;
		if (colo==15)
		{
			cct_showstr(x, y, "      ", colo, 0);
			cct_showstr(x, y + 1, "      ", colo, 0);
			cct_showstr(x, y + 2, "      ", colo, 0);
		}
		else
		{
			cct_showstr(x, y, "╔═╗", colo, 0);
			cct_showstr(x, y + 1, "║", colo, 0);
			cct_showstr(x + 2, y + 1, str, colo, 0);
			cct_showstr(x + 4, y + 1, "║", colo, 0);
			cct_showstr(x, y + 2, "╚═╝", colo, 0);
			x = x + lstep * 2 + 2;
		}
	}
}
void cheat2(int n, int* g, int* a,int b,int d)
{
	int lstep = 0, hstep = 0;
	if (b == 1)
	{
		lstep = 6;
		hstep = 3;
	}
	if (b == 0)
	{

		lstep = 2;
		hstep = 1;
	}
	int x, y;
	cct_getxy(x, y);
	if (b == 1)
	{
		x--;
	}
	int t = 0, r = 0;
	if (d == 0)
	{
		for (int i = 0; i < n; i++)
		{

			for (int j = 0; j < n; j++)
			{

				cct_gotoxy(x, y);
				if (*(g + i * 15 + j) == 1 && *(a + i * 15 + j) == 1)
				{

					cq("〇", 9, b,x,y);

				}
				if (*(g + i * 15 + j) == 1 && *(a + i * 15 + j) == 0)
				{
					cq("〇", 14, b, x, y);
				}
				if (*(g + i * 15 + j) == 0 && *(a + i * 15 + j) == 1)
				{
					cq("〇", 12, b, x, y);
				}
				if (*(g + i * 15 + j) == 1 && *(a + i * 15 + j) == 2)
				{
					cq("×", 9, b, x, y);
				}
				if (*(g + i * 15 + j) == 0 && *(a + i * 15 + j) == 2)
				{
					cq("×", 4, b, x, y);

				}
				x = x + lstep+2*b;
				t++;
			}
			y = y + hstep + b;
			x = x - n * (lstep+2*b);
			r++;
		}
	}
	else
	{
		for (int i = 0; i < n; i++)
		{

			for (int j = 0; j < n; j++)
			{

				cct_gotoxy(x, y);
				if ( *(a + i * 15 + j) == 1)
				{

					cq("〇", 9, b, x, y);

				}
				if (*(a + i * 15 + j) == 0)
				{
					cq("  ", 15, b, x, y);
				}
				if ( *(a + i * 15 + j) == 2)
				{
					cq("×", 4, b, x, y);
				}
				x = x + lstep + 2 * b;
				t++;
			}
			y = y + hstep + b;
			x = x - n * (lstep + 2 * b);
			r++;
		}
	}
	
}