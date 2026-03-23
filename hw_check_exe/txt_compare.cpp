/* 2453172 秦姝玥 计科 */
#include <iostream>
#include "../include/class_aat.h"
#include"txt_compare.h"
#include <sstream>
#include <iomanip>
#include <cstring>
#include <algorithm>

using namespace std;

/* 2453172 秦姝玥 计科 */
#include "txt_compare.h"
#include <iomanip>
#include <cstring>
#include <algorithm>

using namespace std;


// 辅助函数：是否为空白字符
bool txt_compare::is_whitespace(char c) {
	return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

// 核心处理函数：实现 trim 逻辑
string txt_compare::process_string(const string& raw) {
	if (raw.empty()) return "";
	string s = raw;

	size_t start = 0;
	size_t end = s.length();

	bool do_left = (trim_type == "left" || trim_type == "all");
	bool do_right = (trim_type == "right" || trim_type == "all");

	if (do_left) {
		while (start < end && is_whitespace(s[start])) start++;
	}

	if (do_right) {
		while (end > start && is_whitespace(s[end - 1])) end--;
	}
	else {
		// 如果不做 right trim，也要处理一下换行符差异
		if (!CR_CRLF_not_equal) {
			while (end > start && (s[end - 1] == '\r' || s[end - 1] == '\n')) end--;
		}
	}

	if (end <= start) return "";
	return s.substr(start, end - start);
}

// 检查是否算作空行
bool txt_compare::check_is_blank(const string& raw) {
	string processed = process_string(raw);
	return processed.empty();
}

// 跳过行 (使用 stringstream)
void txt_compare::skip_lines(stringstream& ss, int& current_line_num, int count_to_skip) {
	string line;
	int skipped = 0;
	// 只要流没结束，且还没跳够次数
	while (skipped < count_to_skip && getline(ss, line)) {
		current_line_num++;

		// 只有在忽略空行开启时，空行才不算"一行有效数据"
		// 但 skip 的语义通常是"跳过 N 个物理行"还是"逻辑行"？
		// 根据你的原代码逻辑，似乎是跳过 N 个有效行？
		// 这里假设 lineskip 是指跳过物理行（最常用），如果是跳过有效行请告诉我

		// 如果你的原意是：如果开启了 ignore_blank，那么空行就不算在 skipped 计数里
		if (ignore_blank) {
			if (check_is_blank(line)) {
				continue; // 空行不计数，继续读下一行
			}
		}

		skipped++;
	}
}

// 读取下一个有效行 (使用 stringstream)
bool txt_compare::get_next_valid_line(stringstream& ss, int& line_num, string& raw, string& processed) {
	// 循环读取，直到读到一个有效行或者流结束
	while (getline(ss, raw)) {
		line_num++;

		// 处理 getline 可能留下的 \r (Windows 换行符)
		if (!raw.empty() && raw.back() == '\r') {
			raw.pop_back();
		}

		processed = process_string(raw);

		// 如果需要忽略空行，且处理后为空，则丢弃这行，继续读下一行
		if (ignore_blank && processed.empty()) {
			continue;
		}

		// 读到了有效内容
		return true;
	}
	// 读完了
	return false;
}


int txt_compare::get_max_length(const string& s1, const string& s2) {
	return (int)max(s1.length(), s2.length());
}


// 构造函数：直接初始化 stringstream
txt_compare::txt_compare(string f1, string f2, string trim, string disp, int skip, int offset, int max_diff, int max_line, bool ign_blank, bool cr_ne, bool dbg)
	: ss1(f1), ss2(f2) // 初始化列表初始化流
{
	trim_type = trim;
	display_type = disp;
	line_skip = skip;
	line_offset = offset;
	line_max_diffnum = max_diff;
	line_max_linenum = max_line;
	ignore_blank = ign_blank;
	CR_CRLF_not_equal = cr_ne;
	debug = dbg;
	diff_count = 0;
	files_match = 1;
	if (trim_type == "") trim_type = "none";
	if (display_type == "") display_type = "none";
}

void txt_compare::compare() {
	int ln1 = 0;
	int ln2 = 0;

	// 处理 offset
	if (line_offset < 0) skip_lines(ss1, ln1, -line_offset);
	else if (line_offset > 0) skip_lines(ss2, ln2, line_offset);

	// 处理 skip
	if (line_skip > 0) {
		skip_lines(ss1, ln1, line_skip);
		skip_lines(ss2, ln2, line_skip);
	}

	int logic_lines_compared = 0;

	while (true) {
		// 检查最大比对行数
		if (line_max_linenum > 0 && logic_lines_compared >= line_max_linenum) break;

		string raw1, raw2, proc1, proc2;

		// 从流中获取下一行
		bool has1 = get_next_valid_line(ss1, ln1, raw1, proc1);
		bool has2 = get_next_valid_line(ss2, ln2, raw2, proc2);

		// 两个都读完了，退出
		if (!has1 && !has2) break;

		logic_lines_compared++;

		// 比较逻辑
		if (has1 != has2 || proc1 != proc2) {
			files_match = 0;
			diff_count++;

			// 如果是 debug 模式，可以在这里 cout 打印具体的差异行（作业没强制要求就不写）

			// 只要发现一处不同，且不需要统计所有差异，就可以退出了
			// 如果你的作业要求统计 diff_count 用于评分，就不要 break
			// 这里假设只要 files_match = 0 就可以
			// 但如果有 max_diff 限制：
			if (line_max_diffnum > 0 && diff_count >= line_max_diffnum) break;
		}
	}
}

int txt_compare::result() {
	return files_match;
}