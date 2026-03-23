/* 2453172 秦姝玥 计科 */
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
/* 添加自己需要的头文件，注意限制 */
#include "../include/class_cft.h"

using namespace std;

/* 给出各种自定义函数的实现 */
static string IpUintToString(unsigned int ip)
{
	int i1, i2, i3, i4;
	i1 = (ip >> 24) & 0xFF;
	i2 = (ip >> 16) & 0xFF;
	i3 = (ip >> 8) & 0xFF;
	i4 = (ip) & 0xFF;
	return to_string(i1) + "." + to_string(i2) + "." + to_string(i3) + "." + to_string(i4);
}
static unsigned int IpStringToInt(string ip)
{
	int i1, i2, i3, i4;
	for (unsigned int i = 0; i < ip.size(); i++)
	{
		if (ip.at(i) == '.')
			ip.at(i) = ' ';
	}
	stringstream ss(ip);
	ss >> i1 >> i2 >> i3 >> i4;
	unsigned int r = (i1 << 24) | (i2 << 16) | (i3 << 8) | (i4);
	return r;
}

// 辅助函数：去除字符串首尾空格
static string Trim(const string& str)
{
	size_t first = str.find_first_not_of(" \t\r\n");
	if (string::npos == first)
	{
		return str;
	}
	size_t last = str.find_last_not_of(" \t\r\n");
	return str.substr(first, (last - first + 1));
}

// 辅助函数：统一的加载逻辑（替换原有的生成文件逻辑）
static bool LoadAndParseFile(const string& filename, vector<string>& lines)
{
	ifstream in(filename, ios::in | ios::binary);
	if (!in.is_open())
	{
		cout << "文件打开失败" << endl;
		return false;
	}

	string line;
	int lineNum = 0;
	while (getline(in, line))
	{
		lineNum++;
		// 检查长度限制 (原逻辑: 1024字符)
		if (line.length() > 1024)
		{
			// 如果包含CRLF，getline会丢弃LF，但CR可能留在末尾，需考虑
			if (line.length() > 1024 || (line.length() == 1024 && line.back() != '\r')) {
				cout << "非法格式的配置文件，第[" << lineNum << "]行超过最大长度1024." << endl;
				lines.clear();
				return false;
			}
		}

		// 处理 \r (Windows换行符残留)
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}

		// 去除注释 (# 或 //)
		size_t comment_pos = string::npos;
		size_t sharp_pos = line.find('#');
		size_t slash_pos = line.find("//");

		if (sharp_pos != string::npos) comment_pos = sharp_pos;
		if (slash_pos != string::npos) {
			if (comment_pos == string::npos || slash_pos < comment_pos) {
				comment_pos = slash_pos;
			}
		}

		if (comment_pos != string::npos) {
			line = line.substr(0, comment_pos);
		}

		// 去除首尾空白
		string clean_line = Trim(line);

		// 如果行不为空，则存入内存
		if (!clean_line.empty()) {
			lines.push_back(clean_line);
		}
	}
	in.close();
	return true;
}


/***************************************************************************
  函数名称：
  功    能：构造函数
***************************************************************************/
config_file_tools::config_file_tools(const char* const cfgname, const enum BREAK_CTYPE bctype)
{
	this->cfgname = cfgname;
	this->item_separate_character_type = bctype;
	this->m_lines.clear();
	// 直接加载并解析到内存 m_lines 中，不再生成临时文件
	this->m_load_success = LoadAndParseFile(string(cfgname), this->m_lines);
}

/***************************************************************************
  函数名称：
  功    能：构造函数 (string版)
***************************************************************************/
config_file_tools::config_file_tools(const string& cfgname, const enum BREAK_CTYPE bctype)
{
	this->cfgname = cfgname;
	this->item_separate_character_type = bctype;
	this->m_lines.clear();
	// 直接加载并解析到内存 m_lines 中，不再生成临时文件
	this->m_load_success = LoadAndParseFile(cfgname, this->m_lines);
}

/***************************************************************************
  函数名称：析构函数
***************************************************************************/
config_file_tools::~config_file_tools()
{
	// 不再需要删除临时文件
}


/***************************************************************************
  函数名称：
  功    能：判断读配置文件是否成功
***************************************************************************/
bool config_file_tools::is_read_succeeded() const
{
	// 只要加载成功且内容不为空（或根据需求，空文件也算成功但无内容）
	return this->m_load_success;
}

/***************************************************************************
  函数名称：
  功    能：返回配置文件中的所有组
***************************************************************************/
int config_file_tools::get_all_group(vector <string>& ret)
{
	int count = 0;
	// 如果文件开头没有组，按照原逻辑似乎会添加一个空组""，这里简化处理逻辑
	// 遍历内存中的行

	// 检查第一行是否是组，如果不是，且原逻辑要求处理默认组，这里添加逻辑
	if (!m_lines.empty() && m_lines[0].front() != '[') {
		ret.push_back("");
		count++;
	}

	for (const string& line : m_lines)
	{
		if (line.front() == '[' && line.back() == ']')
		{
			// 检查重复
			bool exists = false;
			for (const string& g : ret) {
				if (g == line) {
					exists = true;
					break;
				}
			}
			if (!exists) {
				ret.push_back(line);
				count++;
			}
		}
	}
	return count;
}

/***************************************************************************
  函数名称：
  功    能：查找指定组的所有项并返回项的原始内容
***************************************************************************/
int config_file_tools::get_all_item(const char* const group_name, vector <string>& ret, const bool is_case_sensitive)
{
	int num = 0;
	string target_group;

	// 处理空组名情况
	if (group_name == nullptr || group_name[0] == 0) {
		target_group = ""; // 表示查找文件头部的无组名项
	}
	else {
		target_group = string(group_name);
	}

	bool in_target_group = false;

	// 如果查找的是头部无组名项(且第一行不是组)，则初始状态就在目标组内
	if (target_group.empty()) {
		if (m_lines.empty() || m_lines[0].front() != '[') {
			in_target_group = true;
		}
	}

	for (const string& line : m_lines)
	{
		if (line.front() == '[') // 遇到组定义
		{
			if (target_group.empty()) {
				// 如果我们在找空组，遇到任何组定义都意味着结束
				in_target_group = false;
				// 注意：如果原逻辑支持分散定义的空组，这里不需要break，只需设为false
				// 但通常配置文件中无名组只在最前面。
			}
			else {
				// 比较组名
				bool match = false;
				if (is_case_sensitive) {
					if (line == target_group) match = true;
				}
				else {
					// 大小写不敏感比较
					if (line.length() == target_group.length()) {
						match = true;
						for (size_t k = 0; k < line.length(); k++) {
							if (toupper(line[k]) != toupper(target_group[k])) {
								match = false;
								break;
							}
						}
					}
				}
				in_target_group = match;
			}
		}
		else if (in_target_group) // 在目标组内，且不是组定义行，则为项
		{
			ret.push_back(line);
			num++;
		}
	}
	return num;
}

/***************************************************************************
  函数名称：string版封装
***************************************************************************/
int config_file_tools::get_all_item(const string& group_name, vector <string>& ret, const bool is_case_sensitive)
{
	return get_all_item(group_name.c_str(), ret, is_case_sensitive);
}

/***************************************************************************
  函数名称：取某项的原始内容（=后的所有字符，string方式）
***************************************************************************/
int config_file_tools::item_get_raw(const char* const group_name, const char* const item_name, string& ret, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	vector<string> items;
	// 获取该组下的所有行
	get_all_item(group_name, items, group_is_case_sensitive);

	for (const string& line : items)
	{
		size_t split_pos = string::npos;

		// 根据分隔符类型查找
		if (item_separate_character_type == BREAK_CTYPE::Equal) {
			split_pos = line.find('=');
		}
		else {
			// Space模式：查找第一个空格或Tab
			split_pos = line.find_first_of(" \t");
		}

		if (split_pos == string::npos) continue; // 没有分隔符，跳过

		string key = Trim(line.substr(0, split_pos));

		// 比较 Key
		bool match = false;
		if (item_is_case_sensitive) {
			if (key == item_name) match = true;
		}
		else {
			if (key.length() == string(item_name).length()) {
				match = true;
				for (size_t k = 0; k < key.length(); k++) {
					if (toupper(key[k]) != toupper(item_name[k])) {
						match = false;
						break;
					}
				}
			}
		}

		if (match) {
			// 提取 Value
			// 如果是Equal模式，跳过等号；如果是Space模式，split_pos已经在空白处
			size_t val_start = split_pos;
			if (item_separate_character_type == BREAK_CTYPE::Equal) {
				val_start++; // 跳过 '='
			}

			// 找到Value的起始位置（跳过分隔符后的空白）
			val_start = line.find_first_not_of(" \t", val_start);

			if (val_start != string::npos) {
				ret = line.substr(val_start); // 既然Trim已经处理过行尾，这里取子串即可
			}
			else {
				ret = ""; // 空值
			}
			return 1; // 找到了
		}
	}
	return 0; // 未找到
}

/***************************************************************************
  以下函数均为逻辑封装，只需确保调用修改后的 item_get_raw 即可，
  原有实现大多依赖 item_get_raw，无需大幅修改，保持原逻辑即可。
***************************************************************************/

int config_file_tools::item_get_raw(const string& group_name, const string& item_name, string& ret, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	return this->item_get_raw(group_name.c_str(), item_name.c_str(), ret, group_is_case_sensitive, item_is_case_sensitive);
}

int config_file_tools::item_get_null(const char* const group_name, const char* const item_name, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string ret;
	return this->item_get_raw(group_name, item_name, ret, group_is_case_sensitive, item_is_case_sensitive);
}

int config_file_tools::item_get_null(const string& group_name, const string& item_name, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	return this->item_get_null(group_name.c_str(), item_name.c_str(), group_is_case_sensitive, item_is_case_sensitive);
}

int config_file_tools::item_get_char(const char* const group_name, const char* const item_name, char& value,
	const char* const choice_set, const char def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string ret;
	if (this->item_get_raw(group_name, item_name, ret, group_is_case_sensitive, item_is_case_sensitive))
	{
		if (ret.empty()) {
			// 读到空串
			if (def_value == DEFAULT_CHAR_VALUE) return 0;
			value = def_value;
			return 1;
		}

		char read_val = ret[0]; // 取第一个字符

		// 检查合法性
		if (choice_set != nullptr)
		{
			bool valid = false;
			for (int i = 0; choice_set[i] != 0; i++) {
				if (choice_set[i] == read_val) {
					valid = true;
					break;
				}
			}
			if (!valid) {
				if (def_value == DEFAULT_CHAR_VALUE) return 0;
				value = def_value;
				return 1;
			}
		}
		value = read_val;
		return 1;
	}
	else
	{
		if (def_value == DEFAULT_CHAR_VALUE) return 0;
		value = def_value;
		return 1;
	}
}

int config_file_tools::item_get_char(const string& group_name, const string& item_name, char& value,
	const char* const choice_set, const char def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	return this->item_get_char(group_name.c_str(), item_name.c_str(), value, choice_set, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

int config_file_tools::item_get_int(const char* const group_name, const char* const item_name, int& value,
	const int min_value, const int max_value, const int def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string ret;
	if (this->item_get_raw(group_name, item_name, ret, group_is_case_sensitive, item_is_case_sensitive))
	{
		try {
			// 使用stoi进行转换，能处理前导空格
			size_t idx;
			int temp_val = stoi(ret, &idx);

			// 简单的范围检查
			if (temp_val >= min_value && temp_val <= max_value) {
				value = temp_val;
				return 1;
			}
		}
		catch (...) {
			// 转换失败
		}

		// 转换失败或超出范围，使用默认值
		if (def_value == DEFAULT_INT_VALUE) return 0;
		value = def_value;
		return 1;
	}
	else
	{
		if (def_value == DEFAULT_INT_VALUE) return 0;
		value = def_value;
		return 1;
	}
}

int config_file_tools::item_get_int(const string& group_name, const string& item_name, int& value,
	const int min_value, const int max_value, const int def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	return this->item_get_int(group_name.c_str(), item_name.c_str(), value, min_value, max_value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

int config_file_tools::item_get_double(const char* const group_name, const char* const item_name, double& value,
	const double min_value, const double max_value, const double def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string ret;
	if (this->item_get_raw(group_name, item_name, ret, group_is_case_sensitive, item_is_case_sensitive))
	{
		try {
			size_t idx;
			double temp_val = stod(ret, &idx);

			if (temp_val >= min_value && temp_val <= max_value) {
				value = temp_val;
				return 1;
			}
		}
		catch (...) {
			// 转换失败
		}

		if (def_value == DEFAULT_DOUBLE_VALUE) return 0;
		value = def_value;
		return 1;
	}
	else
	{
		if (def_value == DEFAULT_DOUBLE_VALUE) return 0;
		value = def_value;
		return 1;
	}
}

int config_file_tools::item_get_double(const string& group_name, const string& item_name, double& value,
	const double min_value, const double max_value, const double def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	return this->item_get_double(group_name.c_str(), item_name.c_str(), value, min_value, max_value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

int config_file_tools::item_get_cstring(const char* const group_name, const char* const item_name, char* const value,
	const int str_maxlen, const char* const def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string ret;
	if (this->item_get_raw(group_name, item_name, ret, group_is_case_sensitive, item_is_case_sensitive))
	{
		int max_len = (str_maxlen > MAX_STRLEN) ? MAX_STRLEN : str_maxlen;
		if (max_len < 1) {
			if (str_maxlen > 0) value[0] = 0; // 保护
			return 1; // 逻辑上可能需要返回空串
		}

		// 复制内容
		int copy_len = ret.size();
		if (copy_len >= max_len) copy_len = max_len - 1;

		for (int i = 0; i < copy_len; i++) {
			value[i] = ret[i];
		}
		value[copy_len] = 0;
		return 1;
	}
	else
	{
		if (def_value == DEFAULT_CSTRING_VALUE) return 0;

		int i;
		for (i = 0; def_value[i] != 0 && i < str_maxlen - 1; i++) {
			value[i] = def_value[i];
		}
		value[i] = 0;
		return 1;
	}
}

int config_file_tools::item_get_cstring(const string& group_name, const string& item_name, char* const value,
	const int str_maxlen, const char* const def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)

{
	return item_get_cstring(group_name.c_str(), item_name.c_str(), value, str_maxlen, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

int config_file_tools::item_get_string(const char* const group_name, const char* const item_name, string& value,
	const string& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	if (this->item_get_raw(group_name, item_name, value, group_is_case_sensitive, item_is_case_sensitive))
	{
		return 1;
	}
	else
	{
		if (def_value == DEFAULT_STRING_VALUE) return 0;
		value = def_value;
		return 1;
	}
}

int config_file_tools::item_get_string(const string& group_name, const string& item_name, string& value,
	const string& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	return this->item_get_string(group_name.c_str(), item_name.c_str(), value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}

int config_file_tools::item_get_ipaddr(const char* const group_name, const char* const item_name, unsigned int& value,
	const unsigned int& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	string ret;
	if (this->item_get_raw(group_name, item_name, ret, group_is_case_sensitive, item_is_case_sensitive))
	{
		// 简单校验格式
		int dots = 0;
		for (char c : ret) {
			if (c == '.') dots++;
			else if (!isdigit(c)) { dots = -1; break; } // 非法字符
		}

		if (dots == 3) {
			value = IpStringToInt(ret);
			return 1;
		}
	}

	// 失败或格式错误
	if (def_value == DEFAULT_IPADDR_VALUE) return 0;
	value = def_value;
	return 1;
}

int config_file_tools::item_get_ipaddr(const string& group_name, const string& item_name, unsigned int& value,
	const unsigned int& def_value, const bool group_is_case_sensitive, const bool item_is_case_sensitive)
{
	return this->item_get_ipaddr(group_name.c_str(), item_name.c_str(), value, def_value, group_is_case_sensitive, item_is_case_sensitive);
}