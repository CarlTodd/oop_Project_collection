/* 2453172 秦姝玥 计科 */
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include "../include/class_aat.h"
//如有必要，可以加入其它头文件e
using namespace std;

#if !ENABLE_LIB_COMMON_TOOLS //不使用lib才有效

/* ---------------------------------------------------------------
	 允许加入其它需要static函数（内部工具用）
   ---------------------------------------------------------------- */
static string IpUintToString(u_int ip)
{
	int i1, i2, i3, i4;
	i1 = (ip >> 24) & 0xFF;
	i2 = (ip >> 16) & 0xFF;
	i3 = (ip >> 8) & 0xFF;
	i4 = (ip) & 0xFF;
	return to_string(i1) + "." + to_string(i2) + "." + to_string(i3) + "." + to_string(i4);
}
static u_int IpStringToInt(string ip)
{
	int i1, i2, i3, i4;
	for (unsigned int i = 0; i < ip.size(); i++)
	{
		if (ip.at(i) == '.')
			ip.at(i) = ' ';
	}
	stringstream ss(ip);
	ss >> i1 >> i2 >> i3 >> i4;
	u_int r = (i1 << 24) | (i2 << 16) | (i3 << 8) | (i4);
	return r;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：null
 ***************************************************************************/
args_analyse_tools::args_analyse_tools()
{
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：boolean
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const ST_EXTARGS_TYPE type, const int ext_num, const bool def)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	extargs_bool_default = def;
	if (args_existed != 0 && args_existed != 1)
		args_existed = 0;
	else
		args_existed = 1;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：int_with_default、int_with_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const ST_EXTARGS_TYPE type, const int ext_num, const int def, const int _min, const int _max)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	if (args_existed != 0 && args_existed != 1)
		args_existed = 0;
	else
		args_existed = 1;
	extargs_int_min = _min;
	extargs_int_max = _max;
	if (extargs_type == ST_EXTARGS_TYPE::int_with_default)
	{
		extargs_int_default = def;
		extargs_int_value = extargs_int_default;
	}
	else
	{
		extargs_int_value = def;
	}
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：int_with_set_default、int_with_set_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const enum ST_EXTARGS_TYPE type, const int ext_num, const int def_of_set_pos, const int* const set)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	extargs_int_set = const_cast<int*>(set);
	if (args_existed != 0 && args_existed != 1)
		args_existed = 0;
	else
		args_existed = 1;
	if (extargs_type == ST_EXTARGS_TYPE::int_with_set_default)
	{
		int n = 0;
		for (n = 0; set[n] != INVALID_INT_VALUE_OF_SET; n++)
		{

		}
		if (def_of_set_pos > n || def_of_set_pos < 0)
		{
			extargs_int_default = set[0];
		}
		else
		{
			extargs_int_default = set[def_of_set_pos];
		}
		extargs_int_value = extargs_int_default;
		
	}
	else
	{
		int n = 0;
		for (n = 0; set[n] != INVALID_INT_VALUE_OF_SET; n++)
		{

		}
		if (def_of_set_pos > n || def_of_set_pos < 0)
		{
			extargs_int_value = set[0];
		}
		else
		{
			extargs_int_value = set[def_of_set_pos];
		}
		
	}
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：str、ipaddr_with_default、ipaddr_with_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const ST_EXTARGS_TYPE type, const int ext_num, const string def)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	
	if (args_existed != 0 && args_existed != 1)
		args_existed = 0;
	else
		args_existed = 1;
	if (type == ST_EXTARGS_TYPE::str)
	{
		if (def.size() == 0)
		{
			extargs_string_default = "/";
		}
		else
		{
			extargs_string_default = def;
			extargs_string_value = def;
		}
	}
	else if (type == ST_EXTARGS_TYPE::ipaddr_with_default)
	{
		extargs_ipaddr_default = IpStringToInt(def);
		extargs_ipaddr_value = IpStringToInt(def);
	}
	else
	{
		extargs_ipaddr_value = 0xffffffff;
	}
	
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：str_with_set_default、str_with_set_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const ST_EXTARGS_TYPE type, const int ext_num, const int def_of_set_pos, const string* const set)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	extargs_string_set = const_cast<string*>(set);
	if (args_existed != 0 && args_existed != 1)
		args_existed = 0;
	else
		args_existed = 1;
	if (extargs_type == ST_EXTARGS_TYPE::str_with_set_default)
	{
		int n = 0;
		for (n = 0; set[n] != ""; n++)
		{

		}
		if (def_of_set_pos > n || def_of_set_pos < 0)
		{
			extargs_string_default = set[0];
		}
		else
		{
			extargs_string_default = set[def_of_set_pos];
		}
		extargs_string_value = extargs_string_default;
	}
	else
	{
		int n = 0;
		for (n = 0; set[n] != ""; n++)
		{

		}
		if (def_of_set_pos > n || def_of_set_pos < 0)
		{
			extargs_string_value = set[0];
		}
		else
		{
			extargs_string_value = set[def_of_set_pos];
		}
	}
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：double_with_default、double_with_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const ST_EXTARGS_TYPE type, const int ext_num, const double	def, const double _min, const double _max)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	extargs_double_min = _min;
	extargs_double_max = _max;
	if (args_existed != 0 && args_existed != 1)
		args_existed = 0;
	else
		args_existed = 1;
	if (extargs_type == ST_EXTARGS_TYPE::double_with_default)
	{
		extargs_double_default = def;
		
	}
	else
	{
		
	}
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：double_with_set_default、double_with_set_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const enum ST_EXTARGS_TYPE type, const int ext_num, const int def_of_set_pos, const double* const set)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	extargs_double_set = const_cast<double*>(set);
	if (args_existed != 0 && args_existed != 1)
		args_existed = 0;
	else
		args_existed = 1;
	if (extargs_type == ST_EXTARGS_TYPE::double_with_set_default)
	{
		int n = 0;
		for (n = 0; set[n] != INVALID_DOUBLE_VALUE_OF_SET; n++)
		{

		}
		if (def_of_set_pos > n || def_of_set_pos < 0)
		{
			extargs_double_default = set[0];
		}
		else
		{
			extargs_double_default = set[def_of_set_pos];
		}
		
	}
	else
	{
	
	}
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
args_analyse_tools::~args_analyse_tools()
{
}

/* ---------------------------------------------------------------
	 允许AAT中自定义成员函数的实现（private）
   ---------------------------------------------------------------- */

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：已实现，不要动
 ***************************************************************************/
const string args_analyse_tools::get_name() const
{
	return this->args_name;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：加!!后，只能是0/1
			已实现，不要动
 ***************************************************************************/
const int args_analyse_tools::existed() const
{
	return !!this->args_existed;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：已实现，不要动
 ***************************************************************************/
const int args_analyse_tools::get_int() const
{
	return this->extargs_int_value;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：已实现，不要动
 ***************************************************************************/
const double args_analyse_tools::get_double() const
{
	return this->extargs_double_value;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：已实现，不要动
 ***************************************************************************/
const string args_analyse_tools::get_string() const
{
	return this->extargs_string_value;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：已实现，不要动
 ***************************************************************************/
const unsigned int args_analyse_tools::get_ipaddr() const
{
	return this->extargs_ipaddr_value;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：将 extargs_ipaddr_value 的值从 0x7f000001 转为 "127.0.0.1"
 ***************************************************************************/
const string args_analyse_tools::get_str_ipaddr() const
{
	int i1, i2, i3, i4;
	i1 = (extargs_ipaddr_value >> 24) & 0xFF;
	i2 = (extargs_ipaddr_value >> 16) & 0xFF;
	i3 = (extargs_ipaddr_value >> 8) & 0xFF;
	i4 = (extargs_ipaddr_value) & 0xFF;
	return to_string(i1) + "." + to_string(i2) + "." + to_string(i3) + "." + to_string(i4);
}


/***************************************************************************
  函数名称：
  功    能：
  输入参数：follow_up_args：是否有后续参数
			0  ：无后续参数
			1  ：有后续参数
  返 回 值：返回值-1为参数输入错误，返回值大于0为正确读入的参数个数
  说    明：友元函数
***************************************************************************/
int args_analyse_process(const int argc, const char* const *const argv, args_analyse_tools* const args, const int follow_up_args)
{
	if (argc == 1)
	{
		return 1;
	}
	else
	{
		int cur_argv = 1;
		for (int i = 1; i < argc && argv[i][0] == '-'; i++)
		{
			for (int j = 0; !args[j].get_name().empty(); j++)
			{
				if (argv[i] == args[j].get_name())
				{

					if (args[j].existed() == 0)
						args[j].args_existed = 1;
					else
					{
						cout << "参数[" << args[j].get_name() << "]重复." << endl;
						return -1;
					}
					if (args[j].extargs_num != 0 && argv[i + 1] != NULL)
					{

						if (argv[i + 1][0] == '-' && argv[i + 1][1] == '-')
						{
							cout << "缺少参数" << endl;
							return -1;
						}
						if (args[j].extargs_type == ST_EXTARGS_TYPE::int_with_default)
						{

							args[j].extargs_int_value = atoi(argv[i + 1]);

							int m;
							for (m = 0; argv[i + 1][m] != '\0'; m++)
							{

							}

							if (to_string(args[j].extargs_int_value).size() != m)
							{
								cout << "参数[" << args[j].get_name() << "]的附加参数不是整数. (类型:int, 范围[" << args[j].extargs_int_min << ".." << args[j].extargs_int_max << "] 缺省:" << args[j].extargs_int_default << ")" << endl;
								return -1;
							}
							else
							{
								if (args[j].extargs_int_value > args[j].extargs_int_max ||
									args[j].extargs_int_value < args[j].extargs_int_min)
									args[j].extargs_int_value = args[j].extargs_int_default;
								cur_argv += 2;
							}
						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::int_with_error)
						{
							args[j].extargs_int_value = atoi(argv[i + 1]);
							int m;
							for (m = 0; argv[i + 1][m] != '\0'; m++)
							{

							}
							if (to_string(args[j].extargs_int_value).size() != m)
							{
								cout << "参数[" << args[j].get_name() << "]的附加参数不是整数. (类型:int, 范围[" << args[j].extargs_int_min << ".." << args[j].extargs_int_max << "])" << endl;
								return -1;
							}
							else
							{
								if (args[j].extargs_int_value > args[j].extargs_int_max ||
									args[j].extargs_int_value < args[j].extargs_int_min)
								{
									cout << "参数[" << args[j].get_name() << "]的附加参数值(" << args[j].extargs_int_value << ")非法. (类型:int, 范围[" << args[j].extargs_int_min << ".." << args[j].extargs_int_max << "])" << endl;
									return -1;
								}
								cur_argv += 2;
							}
						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::int_with_set_default)
						{
							args[j].extargs_int_value = atoi(argv[i + 1]);
							int m;
							for (m = 0; argv[i + 1][m] != '\0'; m++)
							{

							}
							if (to_string(args[j].extargs_int_value).size() != m)
							{
								cout << "参数[" << args[j].get_name() << "]的附加参数不是整数. (类型:int, 可取值[";
								if (args[j].extargs_int_set != NULL)
								{
									string s = to_string(*(args[j].extargs_int_set));
									for (int m = 1; *(args[j].extargs_int_set + m) != INVALID_INT_VALUE_OF_SET; m++)
									{
										string s1 = to_string(*(args[j].extargs_int_set + m));
										s = s + "/" + s1;
									}
									cout << s;
								}
								cout << "] 缺省:" << args[j].extargs_int_default << ")" << endl;
								return -1;
							}
							else
							{
								int m = 0;
								for (m = 0; *(args[j].extargs_int_set + m) != INVALID_INT_VALUE_OF_SET; m++)
								{
									if (args[j].extargs_int_value == *(args[j].extargs_int_set + m))
									{
										break;
									}
								}
								if (*(args[j].extargs_int_set + m) == INVALID_INT_VALUE_OF_SET)
								{
									args[j].extargs_int_value = args[j].extargs_int_default;
								}
								cur_argv += 2;
							}
						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::int_with_set_error)
						{
							args[j].extargs_int_value = atoi(argv[i + 1]);
							int m;
							for (m = 0; argv[i + 1][m] != '\0'; m++)
							{

							}
							if (to_string(args[j].extargs_int_value).size() != m)
							{
								cout << "参数[" << args[j].get_name() << "]的附加参数不是整数. (类型:int, 可取值[";
								if (args[j].extargs_int_set != NULL)
								{
									string s = to_string(*(args[j].extargs_int_set));
									for (int m = 1; *(args[j].extargs_int_set + m) != INVALID_INT_VALUE_OF_SET; m++)
									{
										string s1 = to_string(*(args[j].extargs_int_set + m));
										s = s + "/" + s1;
									}
									cout << s;
								}
								cout << "] 缺省:" << args[j].extargs_int_default << ")" << endl;
								return -1;
							}
							else
							{
								int m = 0;
								for (m = 0; *(args[j].extargs_int_set + m) != INVALID_INT_VALUE_OF_SET; m++)
								{
									if (args[j].extargs_int_value == *(args[j].extargs_int_set + m))
									{
										break;
									}
								}
								if (*(args[j].extargs_int_set + m) == INVALID_INT_VALUE_OF_SET)
								{
									cout << "参数[" << args[j].get_name() << "]的附加参数值(" << args[j].extargs_int_value << ")非法. (类型:int, 可取值[";
									if (args[j].extargs_int_set != NULL)
									{
										string s = to_string(*(args[j].extargs_int_set));
										for (int m = 1; *(args[j].extargs_int_set + m) != INVALID_INT_VALUE_OF_SET; m++)
										{
											string s1 = to_string(*(args[j].extargs_int_set + m));
											s = s + "/" + s1;
										}
										cout << s;
									}
									cout << "])" << endl;
									return -1;
								}
								cur_argv += 2;
							}
						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::double_with_default)
						{
							args[j].extargs_double_value = stod(argv[i + 1]);
							int m;
							int point = 0;
							for (m = 0; argv[i + 1][m] != '\0'; m++)
							{
								if (argv[i + 1][m] < '0' || argv[i + 1][m] > '9')
								{
									if (argv[i + 1][m] == '.' || argv[i + 1][m] == '-')
									{

									}
									else
									{
										point = 1;
										break;
									}

								}
							}
							if (point == 1)
							{
								cout << "参数[" << args[j].get_name() << "]的附加参数不是小数. (类型:double, 范围[" << args[j].extargs_double_min << ".." << args[j].extargs_double_max << "] 缺省:" << args[j].extargs_double_default << ")" << endl;
								return -1;
							}
							else
							{
								if (args[j].extargs_double_value > args[j].extargs_double_max ||
									args[j].extargs_double_value < args[j].extargs_double_min)
									args[j].extargs_double_value = args[j].extargs_double_default;
								cur_argv += 2;
							}
						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::double_with_error)
						{
							args[j].extargs_double_value = stod(argv[i + 1]);
							int m;
							int point = 0;
							for (m = 0; argv[i + 1][m] != '\0'; m++)
							{
								if (argv[i + 1][m] < '0' || argv[i + 1][m] > '9')
								{
									if (argv[i + 1][m] == '.' || argv[i + 1][m] == '-')
									{

									}
									else
									{
										point = 1;
										break;
									}

								}
							}
							if (point == 1)
							{
								cout << "参数[" << args[j].get_name() << "]的附加参数不是小数. (类型:double, 范围[" << args[j].extargs_double_min << ".." << args[j].extargs_double_max << "])" << endl;
								return -1;
							}
							else
							{
								if (args[j].extargs_double_value > args[j].extargs_double_max ||
									args[j].extargs_double_value < args[j].extargs_double_min)
								{
									cout << "参数[" << args[j].get_name() << "]的附加参数值(" << args[j].extargs_double_value << ")非法. (类型:double, 范围[" << args[j].extargs_double_min << ".." << args[j].extargs_double_max << "])" << endl;
									return -1;
								}
								cur_argv += 2;
							}
						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::double_with_set_default)
						{
							args[j].extargs_double_value = stod(argv[i + 1]);
							int m;
							int point = 0;
							for (m = 0; argv[i + 1][m] != '\0'; m++)
							{
								if (argv[i + 1][m] < '0' || argv[i + 1][m] > '9')
								{
									if (argv[i + 1][m] == '.' || argv[i + 1][m] == '-')
									{

									}
									else
									{
										point = 1;
										break;
									}

								}
							}
							if (point == 1)
							{
								cout << "参数[" << args[j].get_name() << "]的附加参数不是小数. (类型:double, 可取值[";
								if (args[j].extargs_double_set != NULL)
								{
									string s = to_string(*(args[j].extargs_double_set));
									for (int m = 1; *(args[j].extargs_double_set + m) != INVALID_DOUBLE_VALUE_OF_SET; m++)
									{
										string s1 = to_string(*(args[j].extargs_double_set + m));
										s = s + "/" + s1;
									}
									cout << s;
								}
								cout << "] 缺省:" << args[j].extargs_double_default << ")" << endl;
								return -1;
							}
							else
							{
								int m = 0;
								for (m = 0; *(args[j].extargs_double_set + m) != INVALID_DOUBLE_VALUE_OF_SET; m++)
								{
									if (args[j].extargs_double_value == *(args[j].extargs_double_set + m))
									{
										break;
									}
								}
								if (*(args[j].extargs_double_set + m) == INVALID_DOUBLE_VALUE_OF_SET)
								{
									args[j].extargs_double_value = args[j].extargs_double_default;
								}
								cur_argv += 2;
							}
						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::double_with_set_error)
						{
							args[j].extargs_double_value = stod(argv[i + 1]);
							int m;
							int point = 0;
							for (m = 0; argv[i + 1][m] != '\0'; m++)
							{
								if (argv[i + 1][m] < '0' || argv[i + 1][m] > '9')
								{
									if (argv[i + 1][m] == '.' || argv[i + 1][m] == '-')
									{

									}
									else
									{
										point = 1;
										break;
									}

								}
							}
							if (point == 1)
							{
								cout << "参数[" << args[j].get_name() << "]的附加参数不是小数. (类型:double, 可取值[";
								if (args[j].extargs_double_set != NULL)
								{
									string s = to_string(*(args[j].extargs_double_set));
									for (int m = 1; *(args[j].extargs_double_set + m) != INVALID_DOUBLE_VALUE_OF_SET; m++)
									{
										string s1 = to_string(*(args[j].extargs_double_set + m));
										s = s + "/" + s1;
									}
									cout << s;
								}
								cout << "] 缺省:" << args[j].extargs_double_default << ")" << endl;
								return -1;
							}
							else
							{
								int m = 0;
								for (m = 0; *(args[j].extargs_double_set + m) != INVALID_DOUBLE_VALUE_OF_SET; m++)
								{
									if (args[j].extargs_double_value == *(args[j].extargs_double_set + m))
									{
										break;
									}
								}
								if (*(args[j].extargs_double_set + m) == INVALID_DOUBLE_VALUE_OF_SET)
								{
									cout << "参数[" << args[j].get_name() << "]的附加参数值(" << args[j].extargs_double_value << ")非法. (类型:double, 可取值[";
									if (args[j].extargs_double_set != NULL)
									{
										string s = to_string(*(args[j].extargs_double_set));
										for (int m = 1; *(args[j].extargs_double_set + m) != INVALID_DOUBLE_VALUE_OF_SET; m++)
										{
											string s1 = to_string(*(args[j].extargs_double_set + m));
											s = s + "/" + s1;
										}
										cout << s;
									}
									cout << "])" << endl;
									return -1;
								}
								cur_argv += 2;
							}
						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::str)
						{
							args[j].extargs_string_value = argv[i + 1];
							cur_argv += 2;
						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::str_with_set_default)
						{
							args[j].extargs_string_value = argv[i + 1];
							int m = 0;
							for (m = 0; *(args[j].extargs_string_set + m) != ""; m++)
							{
								if (args[j].extargs_string_value == *(args[j].extargs_string_set + m))
								{
									break;
								}
							}
							if (*(args[j].extargs_string_set + m) == "")
							{
								args[j].extargs_string_value = args[j].extargs_string_default;
							}
							cur_argv += 2;
						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::str_with_set_error)
						{
							args[j].extargs_string_value = argv[i + 1];
							int m = 0;
							for (m = 0; *(args[j].extargs_string_set + m) != ""; m++)
							{
								if (args[j].extargs_string_value == *(args[j].extargs_string_set + m))
								{
									break;
								}
							}
							if (*(args[j].extargs_string_set + m) == "")
							{
								cout << "参数[" << args[j].get_name() << "]的附加参数值(" << args[j].extargs_string_value << ")非法. (类型:string, 可取值[";
								if (args[j].extargs_string_set != NULL)
								{
									string s = *(args[j].extargs_string_set);
									for (int m = 1; *(args[j].extargs_string_set + m) != ""; m++)
									{
										string s1 = *(args[j].extargs_string_set + m);
										s = s + "/" + s1;
									}
									cout << s;
								}
								cout << "])" << endl;
								return -1;
							}
							cur_argv += 2;
						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::ipaddr_with_default)
						{
							args[j].extargs_ipaddr_value = IpStringToInt(string(argv[i + 1]));
							int i1, i2, i3, i4;
							string ip = string(argv[i + 1]);
							for (unsigned int i = 0; i < ip.size(); i++)
							{
								if (ip.at(i) == '.')
									ip.at(i) = ' ';
							}
							stringstream ss(ip);
							ss >> i1 >> i2 >> i3 >> i4;
							if (i1 > 255 || i1 < 0 ||
								i2>255 || i2 < 0 ||
								i3>255 || i3 < 0 ||
								i4>255 || i4 < 0)
							{
								args[j].extargs_ipaddr_value = args[j].extargs_ipaddr_default;
							}
							cur_argv += 2;

						}
						else if (args[j].extargs_type == ST_EXTARGS_TYPE::ipaddr_with_error)
						{
							args[j].extargs_ipaddr_value = IpStringToInt(string(argv[i + 1]));
							int i1, i2, i3, i4;
							string ip = string(argv[i + 1]);
							for (unsigned int i = 0; i < ip.size(); i++)
							{
								if (ip.at(i) == '.')
									ip.at(i) = ' ';
							}
							stringstream ss(ip);
							ss >> i1 >> i2 >> i3 >> i4;
							if (i1 > 255 || i1 < 0 ||
								i2>255 || i2 < 0 ||
								i3>255 || i3 < 0 ||
								i4>255 || i4 < 0)
							{
								cout << "参数[" << args[j].get_name() << "]的附加参数值(" << argv[i + 1] << ")非法. (类型:IP地址)";
								return -1;
							}
							cur_argv += 2;
						}
						i++;
						break;
					}
					else if (args[j].extargs_num == 0)
					{
						cur_argv++;
					}
				}
			}
		}
		return cur_argv;
		
	}
	return 0; //此句根据需要修改
}


/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：友元函数
***************************************************************************/
int args_analyse_print(const args_analyse_tools* const args)
{
	int n = 0;//记录有多少个变量
	int namelen = 4;//变量名最长的获取
	for (n = 0; !args[n].get_name().empty(); n++)
	{
		const string name = args[n].get_name();
		int len = name.length();
		if (len > namelen)
		{
			namelen = len;
		}
	}
	
	int typelen = 4;//类型名最长的获取
	for (int i = 0; i<n; i++)
	{
		ST_EXTARGS_TYPE t = args[i].extargs_type;
		int j = 0;
		for (j = 0; typeprint[static_cast<int>(t)-1][j] != 0; j++)
		{

		}
		if (j > typelen)
		{
			typelen = j;
		}
	}

	int defaultlen = 7;//默认值最长的获取
	for (int i = 0; i < n; i++)
	{
		if (args[i].extargs_type == ST_EXTARGS_TYPE::boolean)
		{
			int len=to_string(args[i].extargs_bool_default).size();
			if (len > defaultlen)
				defaultlen = len;
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::int_with_default|| 
			args[i].extargs_type == ST_EXTARGS_TYPE::int_with_set_default)
		{
			int len = to_string(args[i].extargs_int_default).size();
			if (len > defaultlen)
				defaultlen = len;
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::double_with_default ||
			args[i].extargs_type == ST_EXTARGS_TYPE::double_with_set_default )
		{
			int len = to_string(args[i].extargs_double_default).size();
			if (len > defaultlen)
				defaultlen = len;
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::str_with_set_default)
		{
			int len = args[i].extargs_string_default.size();
			if (len > defaultlen)
				defaultlen = len;
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::ipaddr_with_default)
		{
			string s = IpUintToString(args[i].extargs_ipaddr_default);
			int len = s.size();
			if (len > defaultlen)
				defaultlen = len;
		}
	}

	int existlen = 6;

	int valuelen = 5;//获取输入值的最大长度
	for (int i = 0; i < n; i++)
	{
		if (args[i].extargs_type == ST_EXTARGS_TYPE::boolean)
		{
			if (args[i].existed())
			{
				string b = args[i].existed() ? "true" : "false";
				int len = b.size();
				if (len > valuelen)
					valuelen = len;
			}
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::int_with_default ||
			args[i].extargs_type == ST_EXTARGS_TYPE::int_with_error ||
			args[i].extargs_type == ST_EXTARGS_TYPE::int_with_set_error ||
			args[i].extargs_type == ST_EXTARGS_TYPE::int_with_set_default)
		{
			if (args[i].existed())
			{
				int len = to_string(args[i].get_int()).size();
				if (len > valuelen)
					valuelen = len;
			}
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::double_with_default ||
			args[i].extargs_type == ST_EXTARGS_TYPE::double_with_error ||
			args[i].extargs_type == ST_EXTARGS_TYPE::double_with_set_error ||
			args[i].extargs_type == ST_EXTARGS_TYPE::double_with_set_default)
		{
			if (args[i].existed())
			{
				int len = to_string(args[i].get_double()).size();
				if (len > valuelen)
					valuelen = len;
			}
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::str||
			args[i].extargs_type == ST_EXTARGS_TYPE::str_with_set_default || 
			args[i].extargs_type == ST_EXTARGS_TYPE::str_with_set_error)
		{
			if (args[i].existed())
			{
				int len = args[i].extargs_string_value.size();
				if (len > valuelen)
					valuelen = len;
			}
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::ipaddr_with_default)
		{
			if (args[i].existed())
			{
				string s = IpUintToString(args[i].extargs_ipaddr_value);
				cout << "iplen:" << s.size();
				int len = s.size();
				if (len > valuelen)
					valuelen = len;
			}
		}
	}

	int rangelen = 9;//获取range的最大长度
	for (int i = 0; i < n; i++)
	{
		if (args[i].extargs_type == ST_EXTARGS_TYPE::int_with_default ||
			args[i].extargs_type == ST_EXTARGS_TYPE::int_with_error)
		{
			int len1 = to_string(args[i].extargs_int_min).size();
			int len2 = to_string(args[i].extargs_int_max).size();
			int len = len1 + len2 + 4;
			if (len > rangelen)
				rangelen = len;
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::int_with_set_error ||
			args[i].extargs_type == ST_EXTARGS_TYPE::int_with_set_default)
		{
			int len = -1;
			if (args[i].extargs_int_set != NULL)
			{
				for (int j = 0; *(args[i].extargs_int_set + j) != INVALID_INT_VALUE_OF_SET; j++)
				{
					int len1 = to_string(*(args[i].extargs_int_set + j)).size();
					len = len + 1 + len1;
				}
			}
			if (len > rangelen)
				rangelen = len;
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::double_with_default ||
			args[i].extargs_type == ST_EXTARGS_TYPE::double_with_error )
		{
			int len1 = to_string(args[i].extargs_double_min).size();
			int len2 = to_string(args[i].extargs_double_max).size();
			int len = len1 + len2 + 4;
			if (len > rangelen)
				rangelen = len;
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::double_with_set_default ||
			args[i].extargs_type == ST_EXTARGS_TYPE::double_with_set_error)
		{
			int len = -1;
			if (args[i].extargs_double_set != NULL)
			{
				for (int j = 0; *(args[i].extargs_double_set + j) != INVALID_DOUBLE_VALUE_OF_SET; j++)
				{
					int len1 = to_string(*(args[i].extargs_double_set + j)).size();
					len = len + 1 + len1;
				}
			}
			if (len > rangelen)
				rangelen = len;
		}
		if (args[i].extargs_type == ST_EXTARGS_TYPE::str_with_set_default ||
			args[i].extargs_type == ST_EXTARGS_TYPE::str_with_set_error)
		{
			int len = -1;
			if (args[i].extargs_string_set != NULL)
			{
				for (int j = 0; *(args[i].extargs_string_set + j) != ""; j++)
				{
					int len1 = (*(args[i].extargs_string_set + j)).size();
					len = len + 1 + len1;
				}
			}
			if (len > rangelen)
				rangelen = len;
		}
	}

	cout << setw(namelen + typelen + defaultlen + existlen+ valuelen+ rangelen+6) << setfill('=') << '=' << setfill(' ') << endl;
	cout << left<< setw(namelen+1) << "name" << setw(typelen+1) << "type" << setw(defaultlen+1) << "default" << setw(existlen+1) << "exists" << setw(valuelen+1) << "value" << setw(rangelen +1) << "range/set" << endl;
	cout << setw(namelen + typelen + defaultlen + existlen + valuelen + rangelen + 6) << setfill('=') << '=' << setfill(' ') << endl;
	for (int i = 0; i < n; i++)
	{
		//打印名字
		cout << left << setw(namelen + 1) << args[i].args_name;
		//打印类型
		cout << left << setw(typelen + 1) << typeprint[static_cast<int>(args[i].extargs_type)-1];
		//打印默认值
		if (1)
		{
			if (args[i].extargs_type == ST_EXTARGS_TYPE::boolean)
			{
				cout << left << setw(defaultlen + 1) << (args[i].extargs_bool_default?"true":"false");
			}
			else if (args[i].extargs_type == ST_EXTARGS_TYPE::int_with_default ||
				args[i].extargs_type == ST_EXTARGS_TYPE::int_with_set_default)
			{
				cout << left << setw(defaultlen + 1) << args[i].extargs_int_default;
			}
			else if (args[i].extargs_type == ST_EXTARGS_TYPE::double_with_default ||
				args[i].extargs_type == ST_EXTARGS_TYPE::double_with_set_default)
			{
				cout << left << setw(defaultlen + 1) << to_string(args[i].extargs_double_default);
			}
			else if (args[i].extargs_type == ST_EXTARGS_TYPE::str_with_set_default||
				(args[i].extargs_type == ST_EXTARGS_TYPE::str))
			{
				cout << left << setw(defaultlen + 1) << args[i].extargs_string_default;
			}
			else if (args[i].extargs_type == ST_EXTARGS_TYPE::ipaddr_with_default)
			{
				string s = IpUintToString(args[i].extargs_ipaddr_default);
				cout << left << setw(defaultlen + 1) << s;
			}
			else
			{
				cout << left << setw(defaultlen + 1) << "/";
			}
		}
		//打印存在
		cout << left << setw(existlen + 1) << args[i].args_existed;
		//打印值
		if (1)
		{
			if (args[i].args_existed)
			{
				if (args[i].extargs_type == ST_EXTARGS_TYPE::boolean)
				{
					cout << left << setw(valuelen + 1) << "True";
				}
				if (args[i].extargs_type == ST_EXTARGS_TYPE::int_with_default ||
					args[i].extargs_type == ST_EXTARGS_TYPE::int_with_error ||
					args[i].extargs_type == ST_EXTARGS_TYPE::int_with_set_error ||
					args[i].extargs_type == ST_EXTARGS_TYPE::int_with_set_default)
				{
					cout << left << setw(valuelen + 1) << args[i].get_int();
				}
				if (args[i].extargs_type == ST_EXTARGS_TYPE::double_with_default ||
					args[i].extargs_type == ST_EXTARGS_TYPE::double_with_error ||
					args[i].extargs_type == ST_EXTARGS_TYPE::double_with_set_error ||
					args[i].extargs_type == ST_EXTARGS_TYPE::double_with_set_default)
				{
					cout << left << setw(valuelen + 1) << args[i].get_double();
				}
				if (args[i].extargs_type == ST_EXTARGS_TYPE::str ||
					args[i].extargs_type == ST_EXTARGS_TYPE::str_with_set_default ||
					args[i].extargs_type == ST_EXTARGS_TYPE::str_with_set_error)
				{
					cout << left << setw(valuelen + 1) << args[i].get_string();
				}
				if (args[i].extargs_type == ST_EXTARGS_TYPE::ipaddr_with_default)
				{
					cout << left << setw(valuelen + 1) << args[i].get_str_ipaddr();
				}
			}
			else
			{
				cout << left << setw(valuelen + 1) << "/";
			}
		}
		//打印范围
		if (1)
		{
			if (args[i].extargs_type == ST_EXTARGS_TYPE::int_with_default ||
				args[i].extargs_type == ST_EXTARGS_TYPE::int_with_error)
			{
				string s1 = to_string(args[i].extargs_int_min);
				string s2 = to_string(args[i].extargs_int_max);
				string s = "[" + s1 + ".." + s2 + "]";
				cout << left << setw(rangelen + 1) << s << endl;
			}
			else if (args[i].extargs_type == ST_EXTARGS_TYPE::int_with_set_error ||
				args[i].extargs_type == ST_EXTARGS_TYPE::int_with_set_default)
			{
				
				if (args[i].extargs_int_set != NULL)
				{
					string s = to_string(*(args[i].extargs_int_set));
					for (int j = 1; *(args[i].extargs_int_set + j) != INVALID_INT_VALUE_OF_SET; j++)
					{
						string s1 = to_string(*(args[i].extargs_int_set + j));
						s = s + "/" + s1;
					}
					cout << left << setw(rangelen + 1) << s << endl;
				}
			}
			else if (args[i].extargs_type == ST_EXTARGS_TYPE::double_with_default ||
				args[i].extargs_type == ST_EXTARGS_TYPE::double_with_error)
			{
				string s1 = to_string(args[i].extargs_double_min);
				string s2 = to_string(args[i].extargs_double_max);
				string s = "[" + s1 + ".." + s2 + "]";
				cout << left << setw(rangelen + 1) << s << endl;
			}
			else if (args[i].extargs_type == ST_EXTARGS_TYPE::double_with_set_default ||
				args[i].extargs_type == ST_EXTARGS_TYPE::double_with_set_error)
			{
				if (args[i].extargs_double_set != NULL)
				{
					string s = to_string(*(args[i].extargs_double_set));
					for (int j = 1; *(args[i].extargs_double_set + j) != INVALID_DOUBLE_VALUE_OF_SET; j++)
					{
						string s1 = to_string(*(args[i].extargs_double_set + j));
						s = s + "/" + s1;
					}
					cout << left << setw(rangelen + 1) << s << endl;
				}
			}
			else if (args[i].extargs_type == ST_EXTARGS_TYPE::str_with_set_default ||
				args[i].extargs_type == ST_EXTARGS_TYPE::str_with_set_error)
			{
				if (args[i].extargs_string_set != NULL)
				{
					string s = *(args[i].extargs_string_set);
					for (int j = 1; *(args[i].extargs_string_set+j)!=""; j++)
					{
						string s1 = *(args[i].extargs_string_set + j);
						s = s + "/" + s1;
					}
					cout << left << setw(rangelen + 1) << s << endl;
				}
			}
			else
			{
				cout << left << setw(rangelen + 1) << "/" << endl;
			}
		}
	}
	cout << setw(namelen + typelen + defaultlen + existlen + valuelen + rangelen + 6) << setfill('=') << '=' << setfill(' ') << endl;
	return 0; //此句根据需要修改
}

#endif // !ENABLE_LIB_COMMON_TOOLS
