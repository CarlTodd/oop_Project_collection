/* 2453172 ÇØæ­«h ¼Æ¿Æ*/
#include <iostream>
#include<conio.h>
#include"../include/cmd_console_tools.h"
using namespace std;

int simple_menu(const char* a[],const char* choice)
{
	
	char m;
	for (; 1;)
	{
		cct_cls();
		for (int i = 0; a[i]; i++)
		{
			cout << a[i]<<endl;
		}
		m = _getch();
		if (strchr(choice, m) == 0)
			continue;
		else
			break;
	}
	return m;
	
	

}
int simple_menu(const char* a, const char* choice)
{

	char m;
	for (; 1;)
	{
		cct_cls();
		cout << a << endl;
		m = _getch();
		if (strchr(choice, m) == 0)
			continue;
		else
			break;
	}
	return m;



}
