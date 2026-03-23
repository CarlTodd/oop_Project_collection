/* 2453172 秦姝玥 计科 */
#include<iostream>
#include<conio.h>
#include "../include/cmd_console_tools.h"

using namespace std;


/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
 
***************************************************************************/


int judgee(int* g, int* a, int n,int* f)
{
	
	int b[225] = { 0 };
	int t = 0;
	int z = 0;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (g[i * 15 + j] != a[i * 15 + j])
			{
				*f = i * 15 + j;
				break;
			}
		}
		if (f != 0)
			break;
	}
	if (f == 0)
	{
		return 1;
	}
	for (int i = 0; i < n; i++)
	{
		z = 0;
		for (int j = 0; j < n; j++)
		{
			if (g[i * 15 + j] == 1)
				t++;
			if (g[i * 15 + j] == 0 && t != 0)
			{
				b[i*15+z] = t;
				z++;
				t = 0;
			}
		}
		if (t != 0)
		{
			b[i * 15 + z] = t;
			t = 0;
		}
		t = 0;
	}
	t = 0;
	int c[225] = { 0 };
	t = 0;
	z = 0;
	for (int i = 0; i < n; i++)
	{
		z = 0;
		for (int j = 0; j < n; j++)
		{
			if (a[i* 15 + j] == 1)
				t++;
			if (a[i * 15 + j] == 0 && t != 0)
			{
				c[i * 15 + z] = t;
				z++;
				t = 0;
			}
		}
		if (t != 0)
		{
			c[i * 15 + z] = t;
			t = 0;
		}
		t = 0;
	}
	int e = 1;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (b[i*15+j] != c[i * 15 + j])
			{
				e = 0;
			}
		}
	}
	if (e == 0)
	{

	}


	for (int i = 0; i < n; i++)
	{
		z = 0;
		for (int j = 0; j < n; j++)
		{
			if (g[j * 15 + i] == 1)
				t++;
			if (g[j * 15 + i] == 0 && t != 0)
			{
				b[i*15+z] = t;
				z++;
				t = 0;
			}
		}
		if (t != 0)
		{
			b[i * 15 + z] = t;
			t = 0;
		}
		t = 0;
	}
	for (int i = 0; i < n; i++)
	{
		z = 0;
		for (int j = 0; j < n; j++)
		{
			if (a[j * 15 + i] == 1)
				t++;
			if (a[j * 15 + i] == 0 && t != 0)
			{
				c[i * 15 + z] = t;
				z++;
				t = 0;
			}
		}
		if (t != 0)
		{
			c[i * 15 + z] = t;
			t = 0;
		}
		t = 0;
	}
	
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (b[i * 15 + j] != c[i * 15 + j])
			{
				e = 0;
				break;
			}
		}
	}
	
	
	


	return e;
}

