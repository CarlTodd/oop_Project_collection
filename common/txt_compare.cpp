/* 2453172 秦姝玥 计科 */
#include <iostream>
#include "../include/class_aat.h"
#include"../include/txt_compare.h"
#include <sstream>
#include <iomanip>
#include <cstring>
#include <algorithm>

using namespace std;

// 辅助函数：十六进制转换
string txt_compare::stringToHex(const string& s) {
	stringstream ss;
	for (unsigned char c : s) {
		ss << hex << setw(2) << setfill('0') << (int)c << " ";
	}
	return ss.str();
}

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
		if (!CR_CRLF_not_equal) {
			while (end > start && (s[end - 1] == '\r' || s[end - 1] == '\n')) end--;
		}
	}

	return s.substr(start, end - start);
}

// 检查是否算作空行
bool txt_compare::check_is_blank(const string& raw) {
	string processed = process_string(raw);
	return processed.empty();
}

// 跳过行
void txt_compare::skip_lines(ifstream& fs, int& current_line_num, int count_to_skip) {
	string line;
	int skipped = 0;
	while (skipped < count_to_skip && fs.peek() != EOF) {
		if (!getline(fs, line)) break;
		current_line_num++;

		if (ignore_blank) {
			if (check_is_blank(line)) {
				continue;
			}
		}
		skipped++;
	}
}

// 读取下一个有效行
bool txt_compare::get_next_valid_line(ifstream& fs, int& line_num, string& raw, string& processed) {
	while (getline(fs, raw)) {
		line_num++;
		processed = process_string(raw);

		if (ignore_blank && processed.empty()) {
			continue;
		}
		return true;
	}
	return false;
}

void txt_compare::print_line_content(const string& raw) {
	if (raw.empty()) {
		cout << "<EMPTY>";
	}
	else {
		string out = raw;
		if (!out.empty() && out.back() == '\r') {
			out.pop_back();
			cout << out << "<CR>";
		}
		else {
			cout << out;
		}
	}
}

int txt_compare::get_max_length(const string& s1, const string& s2) {
	return (int)max(s1.length(), s2.length());
}

// 辅助：打印标尺
void txt_compare::print_ruler(int len) {
	if (len < 1) len = 1;
	int width = ((len - 1) / 10 + 1) * 10;

	string dashes(width, '-');
	cout << "\t" << dashes << endl;

	cout << "\t";
	for (int i = 0; i < width / 10; i++) {
		cout << left << setw(10) << i;
	}
	cout << endl;

	cout << "\t";
	for (int i = 0; i < width; i++) {
		cout << (i % 10);
	}
	cout << endl;
	cout << "\t" << dashes << endl;
}

// 辅助：打印 Hex Dump
void txt_compare::print_hex_dump(const string& label, const string& origin_s) {
	string s = "";
	for (char c : origin_s) {
		if (c != '\r') {
			s += c;
		}
	}

	cout << label << "(HEX) :" << endl;

	// 如果去掉CR后是空串，直接打印 <EMPTY>
	if (s.empty()) {
		cout << "<EMPTY>" << endl;
		return;
	}

	int len = (int)s.length();

	for (int i = 0; i < len; i += 16) {
		cout << hex << setfill('0') << setw(8) << right << i << " : ";

		for (int j = 0; j < 16; j++) {
			if (i + j < len) {
				cout << hex << setw(2) << setfill('0')
					<< static_cast<int>(static_cast<unsigned char>(s[i + j]));
			}
			else {
				cout << "  ";
			}

			if (j == 7) cout << " - ";
			else if (j < 15) cout << " ";
		}

		cout << "  ";

		for (int j = 0; j < 16; j++) {
			if (i + j < len) {
				unsigned char c = s[i + j];
				if (c > 32 && c <= 126) {
					cout << (char)c;
				}
				else {
					cout << ".";
				}
			}
		}
		cout << endl;
	}
	cout << dec << setfill(' ');
}

// 辅助：打印带差异高亮的内容
void txt_compare::print_highlighted_content(const string& label, const string& s, const string& s_ref) {
	cct_setcolor(0, 7);
	cout << label << " : ";

	// 【修改点】检测是否“视觉上”为空
	// 如果字符串为空，或者只包含 '\r'，都视为 Empty 进行打印
	bool effectively_empty = true;
	for (char c : s) {
		if (c != '\r') {
			effectively_empty = false;
			break;
		}
	}

	if (effectively_empty) {
		cout << "<EMPTY>";
	}
	else {
		int len = (int)s.length();
		int ref_len = (int)s_ref.length();

		for (int i = 0; i < len; i++) {
			bool is_diff = false;
			if (i < ref_len) {
				if (s[i] != s_ref[i]) is_diff = true;
			}
			else {
				is_diff = true;
			}

			if (is_diff) cct_setcolor(14, 4);
			else cct_setcolor(0, 7);

			unsigned char c = s[i];
			if (c == '\r') { /* CR 忽略 */ }
			else if (c == '\n') { /* LF 忽略 */ }
			else if (c == '\t') { cout << "    "; }
			else { cout << c; }
		}
	}

	cct_setcolor(0, 7);
	cout << "<CR>"; // 强制输出行尾标记
	cct_setcolor(0, 7);
	cout << endl;
}

txt_compare::txt_compare(string f1, string f2, string trim, string disp, int skip, int offset, int max_diff, int max_line, bool ign_blank, bool cr_ne, bool dbg)
{
	filename1 = f1;
	filename2 = f2;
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
	ifstream f1(filename1, ios::binary);
	ifstream f2(filename2, ios::binary);

	if (!f1 || !f2) {
		if (!f1) cout << "[Error] Failed to open File1: " << filename1 << endl;
		if (!f2) cout << "[Error] Failed to open File2: " << filename2 << endl;
		files_match = 0;
		return;
	}

	int ln1 = 0;
	int ln2 = 0;

	if (line_offset < 0) skip_lines(f1, ln1, -line_offset);
	else if (line_offset > 0) skip_lines(f2, ln2, line_offset);

	if (line_skip > 0) {
		skip_lines(f1, ln1, line_skip);
		skip_lines(f2, ln2, line_skip);
	}

	int logic_lines_compared = 0;

	while (true) {
		if (line_max_linenum > 0 && logic_lines_compared >= line_max_linenum) break;

		string raw1, raw2, proc1, proc2;
		bool has1 = get_next_valid_line(f1, ln1, raw1, proc1);
		bool has2 = get_next_valid_line(f2, ln2, raw2, proc2);

		if (!has1 && !has2) break;

		logic_lines_compared++;

		if (has1 != has2 || proc1 != proc2) {
			files_match = 0;
			if (diff_count < 100) {
				diffs[diff_count].lineNum1 = has1 ? ln1 : -1;
				diffs[diff_count].lineNum2 = has2 ? ln2 : -1;
				diffs[diff_count].content1 = proc1;
				diffs[diff_count].content2 = proc2;

				// 如果开启 trim right/all，输出内容也使用处理后的字符串(去除了空格和CR)
				if (trim_type == "right" || trim_type == "all") {
					diffs[diff_count].raw1 = has1 ? proc1 : "";
					diffs[diff_count].raw2 = has2 ? proc2 : "";
				}
				else {
					diffs[diff_count].raw1 = has1 ? raw1 : "";
					diffs[diff_count].raw2 = has2 ? raw2 : "";
				}

				diff_count++;
			}

			// 如果文件结束状态不一致，记录完这条后直接退出，避免重复打印
			if (has1 != has2) {
				break;
			}

			if (line_max_diffnum > 0 && diff_count >= line_max_diffnum) break;
		}
	}
	f1.close();
	f2.close();
}

void txt_compare::result() {
	string sep(100, '=');

	if (files_match) {
		if (diff_count == 0) {
			cout << "比较结果输出：" << endl;
			cout << sep << endl;
			cout << "在指定检查条件下完全一致." << endl;
			cout << sep << endl;
		}
		return;
	}

	if (display_type == "none") {
		cout << "文件不同。" << endl;
		return;
	}

	cout << "文件不同。比较结果输出：" << endl;
	cout << sep << endl;

	for (int i = 0; i < diff_count; i++) {
		int display_ln = -1;
		if (diffs[i].lineNum1 != -1) display_ln = diffs[i].lineNum1;
		else if (diffs[i].lineNum2 != -1) display_ln = diffs[i].lineNum2;

		cout << "第[" << display_ln << " / " << display_ln << "]行 - ";

		if (diffs[i].lineNum1 == -1) {
			cout << "文件1已结束/文件2仍有内容：" << endl;
		}
		else if (diffs[i].lineNum2 == -1) {
			cout << "文件1仍有内容/文件2已结束：" << endl;
		}
		else {
			int diff_idx = 0;
			int len1 = (int)diffs[i].raw1.length();
			int len2 = (int)diffs[i].raw2.length();
			int min_len = min(len1, len2);
			while (diff_idx < min_len && diffs[i].raw1[diff_idx] == diffs[i].raw2[diff_idx]) {
				diff_idx++;
			}
			cout << "第[" << diff_idx << "]个字符开始有差异：" << endl;
		}

		int len1 = (int)diffs[i].raw1.length();
		int len2 = (int)diffs[i].raw2.length();
		print_ruler(max(len1, len2));

		// 打印文件内容
		if (diffs[i].lineNum1 == -1) cout << "文件1 : <EOF>" << endl;
		else print_highlighted_content("文件1", diffs[i].raw1, diffs[i].raw2);

		if (diffs[i].lineNum2 == -1) cout << "文件2 : <EOF>" << endl;
		else print_highlighted_content("文件2", diffs[i].raw2, diffs[i].raw1);

		// 打印 Hex Dump
		if (diffs[i].lineNum1 == -1) {
			cout << "文件1(HEX) :" << endl << "<EOF>" << endl;
		}
		else {
			print_hex_dump("文件1", diffs[i].raw1);
		}

		if (diffs[i].lineNum2 == -1) {
			cout << "文件2(HEX) :" << endl << "<EOF>" << endl;
		}
		else {
			print_hex_dump("文件2", diffs[i].raw2);
		}

		cout << endl;
	}

	cout << sep << endl;
	cout << "在指定检查条件下共" << diff_count << "行有差异." << endl;
	cout << "阅读提示：" << endl;
	cout << "\t1、空行用<EMPTY>标出" << endl;
	cout << "\t2、文件结束用<EOF>标出" << endl;
	cout << "\t3、两行相同列位置的差异字符用亮色标出" << endl;
	cout << "\t4、每行中的CR/LF/VT/BS/BEL用X标出(方便看清隐含字符)" << endl;
	cout << "\t5、每行尾的多余的字符用亮色标出，CR/LF/VT/BS/BEL用亮色X标出(方便看清隐含字符)" << endl;
	cout << "\t6、每行最后用<CR>标出(方便看清隐含字符)" << endl;
	cout << "\t7、中文因为编码问题，差异位置可能报在后半个汉字上，但整个汉字都亮色标出" << endl;
	cout << sep << endl;
}