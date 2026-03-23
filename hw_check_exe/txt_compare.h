/* 2453172 秦姝玥 计科 */
#pragma once
#include <iostream>
#include "../include/class_aat.h"
#include "../include/cmd_console_tools.h"
#include <sstream>  // 解决 ostringstream 报错的核心头文件
#include <iomanip>  // 解决 setw 报错（如果有）
#include <cstring>  // 解决 strrchr, strlen 报错
#include <vector>
#include<fstream>
#include <Windows.h>
//按需加入需要的头文件 
using namespace std;

// 定义句柄，方便后面调用
static const HANDLE __hout = GetStdHandle(STD_OUTPUT_HANDLE);


class txt_compare {
private:
	// 使用 stringstream 替代 string，因为它能自动记录读到哪了
	stringstream ss1;
	stringstream ss2;

	string trim_type;
	string display_type;
	int line_skip;
	int line_offset;
	int line_max_diffnum;
	int line_max_linenum;
	bool ignore_blank;
	bool CR_CRLF_not_equal;
	bool debug;
	int diff_count;
	int files_match;

	// 辅助函数
	string stringToHex(const string& s);
	bool is_whitespace(char c);
	string process_string(const string& raw);
	bool check_is_blank(const string& raw);

	// 修改后的内部函数，接收 stringstream
	void skip_lines(stringstream& ss, int& current_line_num, int count_to_skip);
	bool get_next_valid_line(stringstream& ss, int& line_num, string& raw, string& processed);

public:
	static int get_max_length(const string& s1, const string& s2);

	// 构造函数
	txt_compare(string f1, string f2, string trim = "right", string disp = "none",
		int skip = 0, int offset = 0, int max_diff = 0, int max_line = 0,
		bool ign_blank = false, bool cr_ne = false, bool dbg = false);

	void compare();
	int result();
};
