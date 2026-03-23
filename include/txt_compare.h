/* 2453172 秦姝玥 计科 */
#pragma once
#include <iostream>
#include "../include/class_aat.h"
#include "../include/cmd_console_tools.h"
#include <sstream>  // 解决 ostringstream 报错的核心头文件
#include <iomanip>  // 解决 setw 报错（如果有）
#include <cstring>  // 解决 strrchr, strlen 报错
#include<fstream>
#include <Windows.h>
//按需加入需要的头文件 
using namespace std;

// 定义句柄，方便后面调用
static const HANDLE __hout = GetStdHandle(STD_OUTPUT_HANDLE);


class txt_compare
{
private:
	string filename1;
	string filename2;
	string trim_type;
	string display_type;
	int line_skip;
	int line_offset;
	int line_max_diffnum;
	int line_max_linenum;
	bool ignore_blank;
	bool CR_CRLF_not_equal;
	bool debug;


	// 限制：不使用 STL vector。根据 max_diff 最大 100，我们开固定大小数组。
	struct DiffRecord {
		int lineNum1; // -1 表示 EOF
		int lineNum2;
		string content1;
		string content2;
		string raw1;
		string raw2;
	};
	DiffRecord diffs[105];
	int diff_count;
	int files_match;

	// 辅助函数：十六进制转换（按作业要求提炼）
	string stringToHex(const string& s);

	// 辅助函数：是否为空白字符（作业定义：空格、tab、回车、换行）
	bool is_whitespace(char c);

	// 核心处理函数：实现 trim 逻辑
	string process_string(const string& raw);

	// 检查是否算作空行 (ignore_blank 逻辑)
	bool check_is_blank(const string& raw);

	// 跳过行（处理 lineskip 和 lineoffset）
	// 返回实际跳过的物理行数
	void skip_lines(ifstream& fs, int& current_line_num, int count_to_skip);

	// 读取下一个有效行用于比较
	// 返回 false 表示 EOF
	bool get_next_valid_line(ifstream& fs, int& line_num, string& raw, string& processed);
	void print_line_content(const string& raw);



	int get_max_length(const string& s1, const string& s2);

	// 辅助：打印标尺
	// 辅助：打印标尺 (修正长度逻辑)
	void print_ruler(int len);

	// 辅助：打印 Hex Dump
	// 辅助：打印 Hex Dump (完美格式修复版)
	// 辅助：打印 Hex Dump (完美对齐标准版)
	// 辅助：打印 Hex Dump (修正：地址右对齐 + 空格显示为点)
	// 辅助：打印 Hex Dump (修正：去除0d，地址右对齐，空格变点)
	void print_hex_dump(const string& label, const string& origin_s);

	// 辅助：打印带差异高亮的内容
	// diff_idx: 从第几个字符开始不同
	// 辅助：打印带差异高亮的内容
	// 辅助：打印带差异高亮的内容（逐字符精准比对版）
	// s: 当前要打印的字符串
	// s_ref: 用来对比的参考字符串（对方的字符串）
	// 辅助：打印带差异高亮的内容（修正：去除CR前的多余空格）
	void print_highlighted_content(const string& label, const string& s, const string& s_ref);
public:
	txt_compare(string f1, string f2, string trim, string disp, int skip, int offset, int max_diff, int max_line, bool ign_blank, bool cr_ne, bool dbg);
	void compare();
	void result();
};
