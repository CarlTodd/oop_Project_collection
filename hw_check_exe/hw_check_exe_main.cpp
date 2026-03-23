/*2453172 秦姝玥 计科*/
#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<iomanip>
#include<sstream>
#include<string>
#include <conio.h>
#include <Windows.h>
#include <ctime>
#include <stdio.h> 
#include"../include/class_cft.h"
#include"../include/class_aat.h"
#include"txt_compare.h"
#include "../include_mariadb_x86/mysql/mysql.h"      // mysql特有
const string UNSET_MARK = "###UNSET###";
using namespace std;
/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
#define TIMER_NEW_VERSION	1

#if TIMER_NEW_VERSION

 //新版本定时器（CreateTimerQueueTimer函数及相关配套函数，适用于多线程）
 //仅<Windows.h>即可，不需要其它头文件

#else

 //旧版本定时器（timeSetEvent函数及相关配套函数，不适用多线程）
#include <mmsystem.h>
#pragma comment(lib,"Winmm.lib")

#endif
string GetTimeStr() {
	// 1. 获取当前时间戳
	time_t now = time(nullptr);

	// 2. 转换为本地时间结构体
	struct tm t;
	// 使用安全版本的 localtime_s (Windows/VS推荐)
	localtime_s(&t, &now);
	// 如果是 Linux 或旧版编译器，用: struct tm* t = localtime(&now);

	// 3. 格式化输出
	stringstream ss;
	ss << (t.tm_year + 1900) << "-"
		<< setfill('0') << setw(2) << (t.tm_mon + 1) << "-"
		<< setfill('0') << setw(2) << t.tm_mday << " "
		<< setfill('0') << setw(2) << t.tm_hour << ":"
		<< setfill('0') << setw(2) << t.tm_min << ":"
		<< setfill('0') << setw(2) << t.tm_sec;

	return ss.str();
}
string GetTimeStr2() {
	// 1. 获取当前时间戳
	time_t now = time(nullptr);

	// 2. 转换为本地时间结构体
	struct tm t;
	// 使用安全版本的 localtime_s (Windows/VS推荐)
	localtime_s(&t, &now);
	// 如果是 Linux 或旧版编译器，用: struct tm* t = localtime(&now);

	// 3. 格式化输出
	stringstream ss;
	ss << (t.tm_year + 1900) << "-"
		<< setfill('0') << setw(2) << (t.tm_mon + 1) << "-"
		<< setfill('0') << setw(2) << t.tm_mday << "-"
		<< setfill('0') << setw(2) << t.tm_hour << "-"
		<< setfill('0') << setw(2) << t.tm_min << "-"
		<< setfill('0') << setw(2) << t.tm_sec;

	return ss.str();
}
/* 定义各种返回类型 */
enum class CheckExec_Errno {
	ok = 0,
	create_timer_id_failed,		//创建定时器ID失败
	popen_faliled,		//管道方式打开可执行文件失败
	start_timer_failed,	//启动定时器失败
	timeout,				//超时
	max_output,			//达到设定的输出上限（死循环输出，反正肯定不对了）
	killed_by_callback, //死循环（超时且fgetc阻塞）
	max
};

/***************************************************************************
  函数名称：
  功    能：CheckExec_Errno的输出
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
ostream& operator<<(ostream& out, const CheckExec_Errno& eno)
{
	switch (eno) {
	case CheckExec_Errno::ok:
		out << "正确运行";
		break;
	case CheckExec_Errno::create_timer_id_failed:
		out << "定时器创建失败";
		break;
	case CheckExec_Errno::popen_faliled:
		out << "管道方式打开失败";
		break;
	case CheckExec_Errno::start_timer_failed:
		out << "启动定时器失败";
		break;
	case CheckExec_Errno::timeout:
		out << "超时";
		break;
	case CheckExec_Errno::max_output:
		out << "超过输出上限";
		break;
	case CheckExec_Errno::killed_by_callback:
		out << "死循环";
		break;
	default:
		out << "未知的错误";
		break;
	}//end of switch
	return out;
}

class st_CheckExec {
protected:
	/* 初始化的4个参数 */
	string full_exec_cmd;	//完整的执行命令（用于_popen）
	string exec_name;		//exe文件名（用于taskkill）
	int    cfg_timeout;		//设置的超时（秒）
	int    max_output_len;	//读取输出的最大长度

	FILE* fp_exe;
	int    time_count;

#if TIMER_NEW_VERSION
	HANDLE		timer_id; //定时器ID
#else
	MMRESULT     timer_id; //定时器ID
#endif
	LARGE_INTEGER time_tick;
	LARGE_INTEGER begin_time;
	LARGE_INTEGER end_time;

	CheckExec_Errno eno;  //错误号（不能叫errno）

	int  start_timer();
	void stop_timer();
	int  stop(CheckExec_Errno eno);
public:
	ostringstream msg; //存放输出
	int              running();
	double           get_running_time() const;
	string          get_full_cmd_exec() const;
	CheckExec_Errno get_errno() const;
	int              reset(); //重置，进行下次运行
	st_CheckExec(const string& full_exec_cmd, const string& exec_name, int max_output_len, int timeout_second);
	~st_CheckExec();

	/* 回调函数声明为友元 */
#if TIMER_NEW_VERSION
	friend void CALLBACK timeout_process(PVOID lpParameter, BOOLEAN TimerOrWaitFired);
#else
	friend void CALLBACK timeout_process(UINT uTimerID, UINT uMsg, DWORD dwUser, DWORD dw1, DWORD dw2);
#endif
};

#if TIMER_NEW_VERSION
static void CALLBACK timeout_process(PVOID ExtParameter, BOOLEAN TimerOrWaitFired);
#else
static void CALLBACK timeout_process(UINT uTimerID, UINT uMsg, DWORD ExtParameter, DWORD dw1, DWORD dw2);
#endif

/***************************************************************************
  函数名称：
  功    能：回调函数因为已经限定了类型，不能是成员函数
  输入参数：dwUser：启动定时器时传入了this指针
  返 回 值：
  说    明：设置了1秒定时器，因此每秒会触发一次，
***************************************************************************/
#if TIMER_NEW_VERSION
static void CALLBACK timeout_process(PVOID ExtParameter, BOOLEAN TimerOrWaitFired)
#else
static void CALLBACK timeout_process(UINT uTimerID, UINT uMsg, DWORD ExtParameter, DWORD dw1, DWORD dw2)
#endif
{
	st_CheckExec* my_exe = (st_CheckExec*)ExtParameter;

	/* 判断是否超时时间到（置标记，具体杀任务等操作到回调函数外面处理） */
	if (++my_exe->time_count >= my_exe->cfg_timeout) {
		my_exe->eno = CheckExec_Errno::timeout;

		/* 死机防止：
			前提：如果程序运行后没有任何输出，会导致running函数中while循环的fgetc函数阻塞（不返回），此时即使置了timeout，也无法进入running函数的while循环中，导致无法结束
					例：一个需要输入的程序，用 cmd_style = normal 方式运行，导致没有任何输入，会阻塞fgetc
			处理：在本回调函数中调用taskkill
			注意：在回调函数尽量不执行长时间操作，否则可能会带来阻塞或延迟风险，因此做一个预防性处理，只有超时后running不处理，才在本函数中taskkill
		*/
		int delta = my_exe->cfg_timeout < 5 ? my_exe->cfg_timeout * 2 : 5; //预防性处理：超时<5秒，两倍时间，>=5，加5秒
		if (my_exe->time_count >= my_exe->cfg_timeout + delta) {
			//cout << "timeout = " << my_exe->time_count << " " << my_exe->msg.str().length() << " " << my_exe->eno << endl;
			my_exe->stop(CheckExec_Errno::killed_by_callback);
		}
	}
}

/***************************************************************************
  函数名称：
  功    能：启动定时器
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
int st_CheckExec::start_timer()
{
#if TIMER_NEW_VERSION
	//	this->timer_queue = CreateTimerQueue();
	//	if (this->timer_queue == NULL) {
	//		this->eno = CheckExec_Errno::create_timer_queue_failed;
	//		return -1;
	//	}
		/* 参数解释：
		   this->timer_id  ：定时器句柄
		   NULL            ：定时器队列句柄（NULL表示和默认队列相关，this->timer_queue则表示新建队列）
		   timeout_process ：回调函数
		   this            ：回调函数的附加参数（一个任意类型的指针）
		   0               ：定时器延迟启动时间（ms）
		   1000            ：定时器间隔（ms）
		   NULL            ：标记位

		   ChangeTimerQueueTimer：改变定时器设置
		   DeleteTimerQueueTimer：删除定时器
		*/
	if (CreateTimerQueueTimer(&this->timer_id, NULL, timeout_process, this, 1000, 1000, NULL) == 0) {
		this->eno = CheckExec_Errno::create_timer_id_failed;
		return -1;
	}
#else
	/* 启动定时器（间隔1000ms，精度100ms） */
	this->timer_id = timeSetEvent(1000, 100, timeout_process, (DWORD_PTR)this, TIME_PERIODIC);
	if (timer_id == NULL) {
		this->eno = CheckExec_Errno::create_timer_id_failed;
		return -1;
	}
#endif

	/* 计时器清0 */
	this->time_count = 0;

	/* 开始时间计数 */
	QueryPerformanceFrequency(&this->time_tick);	//获得硬件支持的高精度计数器的频率
	QueryPerformanceCounter(&this->begin_time);	//获得初始硬件定时器计数

	return 0;
}

/***************************************************************************
  函数名称：
  功    能：删除定时器
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void st_CheckExec::stop_timer()
{
#if TIMER_NEW_VERSION
	if (this->timer_id != NULL) {
		DeleteTimerQueueTimer(NULL, this->timer_id, NULL);
		this->timer_id = NULL;
	}
#else
	if (this->timer_id != NULL) {
		timeKillEvent(this->timer_id);
		this->timer_id = NULL;
	}
#endif
	return;
}

/***************************************************************************
  函数名称：
  功    能：删除定时器，杀掉正在运行的任务
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
int st_CheckExec::stop(CheckExec_Errno no)
{
	this->stop_timer();
	QueryPerformanceCounter(&this->end_time);//获得终止硬件定时器计数

	this->eno = no;

	/* 如果非正常结束，用 killtask 命令杀掉超时进程
		1、exe文件名为不带路径的裸文件名
		2、如果之后的 _pclose() 不返回（程序死掉），说明 taskkill 可能未成功 */
	if (this->eno != CheckExec_Errno::ok) {
		char cmd_taskkill[512];
		sprintf(cmd_taskkill, "taskkill /f /t /im %s 1>nul 2>&1", this->exec_name.c_str());
		system(cmd_taskkill);
	}

	/* 关闭文件（必须在taskkill之后，如果_plose不返回，说明task_kill可能未执行成功） */
	if (this->fp_exe) {
		_pclose(this->fp_exe);
		this->fp_exe = NULL;
	}
	return 0;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
string st_CheckExec::get_full_cmd_exec() const
{
	return this->full_exec_cmd;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
CheckExec_Errno st_CheckExec::get_errno() const
{
	return this->eno;
}

/***************************************************************************
  函数名称：
  功    能：获取定时器的运行时间(ms)
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
double st_CheckExec::get_running_time() const
{
	return double(this->end_time.QuadPart - this->begin_time.QuadPart) / double(time_tick.QuadPart);
}

/***************************************************************************
  函数名称：
  功    能：如果有必要，可以reset后重复运行
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
int st_CheckExec::reset()
{
	this->time_count = 0;
	this->fp_exe = NULL;
	this->timer_id = NULL;
	this->eno = CheckExec_Errno::ok;
	this->msg.str("");

	return 0;
}

/***************************************************************************
  函数名称：
  功    能：构造函数
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
st_CheckExec::st_CheckExec(const string& full_exec_cmd, const string& exec_name, int max_output_len, int timeout_second)
{
	this->full_exec_cmd = full_exec_cmd;
	this->exec_name = exec_name;
	this->max_output_len = max_output_len;
	this->cfg_timeout = timeout_second;

	this->time_count = 0;
	this->fp_exe = NULL;
	this->timer_id = NULL;
	this->eno = CheckExec_Errno::ok;
	this->msg.str("");
}

/***************************************************************************
  函数名称：
  功    能：析构函数
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
st_CheckExec::~st_CheckExec()
{
	if (this->timer_id != NULL)
		this->stop_timer();

	/* 如果非正常结束，生成 killtask 命令，杀掉超时进程（exe文件名一定要正确） */
	if (this->eno != CheckExec_Errno::ok) {
		char cmd_taskkill[512];
		sprintf(cmd_taskkill, "taskkill /f /t /im %s 1>nul 2>&1", this->exec_name.c_str());
		system(cmd_taskkill);
	}

	/* 关闭文件（必须在taskkill之后） */
	if (this->fp_exe) {
		_pclose(this->fp_exe);
		this->fp_exe = NULL;
	}
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
int st_CheckExec::running()
{
	/* 第1步：以 r 方式打开要运行的exe文件
		r ：行结束符是\n
		rb：行结束符是\r\n */
	if ((this->fp_exe = _popen(this->full_exec_cmd.c_str(), "rb")) == NULL) {
		this->eno = CheckExec_Errno::popen_faliled;
		return -1;
	}

	/* 启动定时器 */
	if (this->start_timer() < 0) { //启动定时器(1秒)
		this->msg << "启动定时器错误" << endl;
		this->eno = CheckExec_Errno::start_timer_failed;
		return -1;
	}

	/* 第2步：从fp_exe中读数据（模拟exe的输出），放入 */
	signed char ch;
	int  ch_num = 0;

	/* 循环未结束表示程序运行未结束，因此回调函数会在循环中被触发，回调函数执行完成后，仍然停留在循环中 */
	while ((ch = fgetc(this->fp_exe)) != EOF) {
		this->msg << ch; //循环输出到msg中
		++ch_num;
#if 0 //如果需要，打开后看程序输出信息
		//		cout << "num=" << ch_num << " ch=" << int(ch) << endl;
		if (ch_num % 256 == 0) { //没256个输出打印一次
			cout << ch_num << ' ';
			cout << msg.str() << endl;
		}
#endif
		/* 超时：emo已在回调函数中设置，回调函数执行完成后会执行到此处 */
		if (this->eno == CheckExec_Errno::timeout) {
			this->stop(CheckExec_Errno::timeout);
			return -1;
		}

		/* 超长 */
		if (ch_num >= this->max_output_len) {
			this->stop(CheckExec_Errno::max_output);
			return -1;
		}
	} //end of while

	/* 执行到此，有两种情况，分开处理
		1、程序已执行完成（读到了EOF），正常结束，停止定时器即可
		2、因为死循环/fgetc阻塞（没有任何输出导致fgetc不返回），这种情况能执行到此处，说明是回调函数杀的进程 */
	if (this->eno == CheckExec_Errno::killed_by_callback)
		return -1;

	/* 正常结束 */
	this->stop(CheckExec_Errno::ok);
	return 0;
	return 0;
}
int CheckPathType(const std::string& path)
{
	DWORD attr = GetFileAttributesA(path.c_str());

	if (attr == INVALID_FILE_ATTRIBUTES) {
		return 0; // 不存在
	}

	if (attr & FILE_ATTRIBUTE_DIRECTORY) {
		return 2; // 是目录
	}

	return 1; // 是文件
}
bool IsFileExist(const string& path)
{
	FILE* fp = fopen(path.c_str(), "rb"); // 尝试打开
	if (fp != NULL)
	{
		fclose(fp); // 记得关闭！
		return true; // 存在
	}
	return false; // 不存在
}
bool CheckDirExist(const std::string& path) {
	return CheckPathType(path) == 2;
}
string EnsurePathSlash(string path) {
	if (path.empty()) return "";
	char last = path.back();
	if (last != '\\' && last != '/') {
		path += '\\';
	}
	return path;
}
static void usage(const char* const full_procname)
{
	const int offset_len = 7;
	const char *procname = strrchr(full_procname, '\\');
	if (procname == NULL)
		procname = full_procname;
	ostringstream msg;
	/* 本程序的特殊示例 */
	msg << "e.g.  :" << endl;
	msg << setw(offset_len) << ' ' << procname << " --checkname 3-b3                 : 按配置文件[3-b3]组的设定检查exe的运行结果" << endl;
	msg << setw(offset_len) << ' ' << procname << " --checkname 3-b3 --checkcfg_only : 检查配置文件[3-b3]组的设定是否正确" << endl;
	msg << setw(offset_len) << ' ' << procname << " --checkname 3-b3 --debug trace   : 按配置文件[3-b3]组的设定检查exe的运行结果，打印所有调试信息" << endl;
	msg << endl;
	cout << msg.str() << endl;
}
struct database_setting
{
	string db_host;
	string db_port;
	string db_name;
	string db_username;
	string db_passwd;
	string db_curr_term;
	string db_cno_list;
};
struct hw_check_cfg {
	string include; // 默认为空

	// === 填入老师要求的默认值 ===
	string exe_style = "multi";
	string name_list = "database";
	string single_exe_dirname = "<EMPTY>";
	string multi_exe_main_dirname = "<EMPTY>";
	string multi_exe_sub_dirname = "<EMPTY>";
	string demo_exe_name = "<EMPTY>";
	string stu_exe_name = "<EMPTY>";
	string cmd_style = "normal";
	string pipe_get_input_data_exe_name = "<EMPTY>";
	string pipe_data_file = "<EMPTY>";
	string redirection_data_dirname = "<EMPTY>";

	int timeout = 1;
	int max_output_len = 1024; // 之前是 0，现在改 1024

	// tc 系列参数
	string tc_trim = "none";
	int tc_lineskip = 0;
	int tc_lineoffset = 0;
	int tc_ignoreblank = 0;
	int tc_not_ignore_linefeed = 0;
	int tc_maxdiff = 0;
	int tc_maxline = 0;
	string tc_display = "none"; // 截图是 nono，应该是 typo，建议写 none

	int items_num = 0;
	int items_begin = 0;
	int items_end = 0;

	// vector 默认是空的，不用管
	vector<string> item_gname;
	vector<string> item_fname;
	vector<string> item_args;
};
int txt_comp_tools(string f1, string f2, const hw_check_cfg& mycfg)
{
	string tc_trim = mycfg.tc_trim;
	string tc_display = mycfg.tc_display;
	int tc_lineskip = mycfg.tc_lineskip;
	int tc_lineoffset = mycfg.tc_lineoffset;
	int tc_ignoreblank = mycfg.tc_ignoreblank;
	int tc_not_ignore_linefeed = mycfg.tc_not_ignore_linefeed;
	int tc_maxdiff = mycfg.tc_maxdiff;
	int tc_maxline = mycfg.tc_maxline;
	txt_compare t(f1, f2, tc_trim, tc_display, tc_lineskip, tc_lineoffset, tc_maxdiff, tc_maxline, tc_ignoreblank, tc_not_ignore_linefeed);
	t.compare();
	return t.result();

}
void read_setting(config_file_tools& scfg,database_setting& set)
{
	scfg.item_get_string("[数据库]", "db_host", set.db_host);
	scfg.item_get_string("[数据库]", "db_port", set.db_port);
	scfg.item_get_string("[数据库]", "db_name", set.db_name);
	scfg.item_get_string("[数据库]", "db_username", set.db_username);
	scfg.item_get_string("[数据库]", "db_passwd", set.db_passwd);
	scfg.item_get_string("[数据库]", "db_curr_term", set.db_curr_term);
	scfg.item_get_string("[数据库]", "db_cno_list", set.db_cno_list);
}
void read_group(config_file_tools& scfg,string groupname, hw_check_cfg& mycfg)
{

	scfg.item_get_string(groupname, "exe_style", mycfg.exe_style);
	scfg.item_get_string(groupname, "name_list", mycfg.name_list);
	scfg.item_get_string(groupname, "single_exe_dirname", mycfg.single_exe_dirname);
	scfg.item_get_string(groupname, "multi_exe_main_dirname", mycfg.multi_exe_main_dirname);
	scfg.item_get_string(groupname, "multi_exe_sub_dirname", mycfg.multi_exe_sub_dirname);
	scfg.item_get_string(groupname, "stu_exe_name", mycfg.stu_exe_name);
	scfg.item_get_string(groupname, "demo_exe_name", mycfg.demo_exe_name);
	scfg.item_get_string(groupname, "cmd_style", mycfg.cmd_style);
	scfg.item_get_string(groupname, "pipe_get_input_data_exe_name", mycfg.pipe_get_input_data_exe_name);
	scfg.item_get_string(groupname, "pipe_data_file", mycfg.pipe_data_file);
	scfg.item_get_string(groupname, "redirection_data_dirname", mycfg.redirection_data_dirname);
	scfg.item_get_int(groupname, "timeout", mycfg.timeout, 1, 3600);
	scfg.item_get_int(groupname, "max_output_len", mycfg.max_output_len, 1, 65536);
	scfg.item_get_string(groupname, "tc_trim", mycfg.tc_trim);
	scfg.item_get_int(groupname, "tc_lineskip", mycfg.tc_lineskip, 0, 100);
	scfg.item_get_int(groupname, "tc_lineoffset", mycfg.tc_lineoffset, -100, 100);
	scfg.item_get_int(groupname, "tc_ignoreblank", mycfg.tc_ignoreblank, 0, 1);
	scfg.item_get_int(groupname, "tc_not_ignore_linefeed", mycfg.tc_not_ignore_linefeed, 0, 1);
	scfg.item_get_int(groupname, "tc_maxdiff", mycfg.tc_maxdiff, 0, 100);
	scfg.item_get_int(groupname, "tc_maxline", mycfg.tc_maxline, 0, 10000);
	scfg.item_get_string(groupname, "tc_display", mycfg.tc_display);
	scfg.item_get_int(groupname, "items_num", mycfg.items_num, 1, 1024);
	scfg.item_get_int(groupname, "items_begin", mycfg.items_begin, 1, 1024);
	scfg.item_get_int(groupname, "items_end", mycfg.items_end, 1, 1024);
	
	if (mycfg.items_num != mycfg.item_gname.size())
	{
		mycfg.item_gname.resize(mycfg.items_num +1, UNSET_MARK);
	}
	for (int j = mycfg.items_begin; j < mycfg.items_end + 1; j++)
	{
		string gname="-";
		scfg.item_get_string(groupname, "item_gname_" + to_string(j), gname);
		if (gname != "-")
		{
			mycfg.item_gname.at(j)= gname;
		}
	}
	if (mycfg.items_num != mycfg.item_fname.size())
	{
		mycfg.item_fname.resize(mycfg.items_num+1, UNSET_MARK);
	}
	for (int j = mycfg.items_begin; j < mycfg.items_end + 1; j++)
	{
		string fname = "-";
		scfg.item_get_string(groupname, "item_fname_" + to_string(j), fname);
		if (fname != "-")
		{
			mycfg.item_fname.at(j) = fname;
		}
		
	}
	if (mycfg.items_num != mycfg.item_args.size())
	{
		mycfg.item_args.resize(mycfg.items_num+1, UNSET_MARK);
	}
	for (int j = mycfg.items_begin; j < mycfg.items_end + 1; j++)
	{
		string args="-";
		scfg.item_get_string(groupname, "item_args_" + to_string(j), args);
		if (args != "-")
		{
			mycfg.item_args.at(j) = args;
		}
		
	}
}
int readconfig_hw_cfg(database_setting &set,vector<hw_check_cfg>& mycfg,vector<string>&groups, const string fname = "hw_check_exe.cfg")
{
	config_file_tools scfg(fname); //分隔符是=

	if (scfg.is_read_succeeded() == 0) {
		cout << "配置文件[" << fname << "]读取有错." << endl;
		return -1;
	}

	/* 定义本应用程序相关配置项的结构体，每个数据的具体类型根据实际用途决定 */
	
	read_setting(scfg, set);
	scfg.get_all_group(groups);
	mycfg.resize(groups.size());
	for (int i = 1; i < signed(groups.size()); i++)
	{
		scfg.item_get_string(groups.at(i), "include", mycfg[i-1].include);
		if (mycfg[i-1].include != "")
		{
			read_group(scfg, mycfg[i-1].include, mycfg[i-1]);
		}
		read_group(scfg, groups.at(i), mycfg[i-1]);
	}

	/* 后续程序执行，在后续程序中会用到mycfg的各项配置 */

	return 0;
}
struct student
{
	string class_no; // 课号 (如 3-b3)
	string id;       // 学号
	string name;     // 姓名
	// 也可以存一下该学生的测试结果
	vector<int> results;
	int status_counts[(int)CheckExec_Errno::max] = { 0 };

	// 统计 TC (txt_compare) 通过的总数
	int tc_passed_count = 0;
};
int connectSQL(database_setting &set,vector<student>& stulist)
{
	const char* dbserver = "10.80.42.244";
	const char* dbuser = "hwapp_oop";
	const char* dbpasswd = "hwapp_2025*OoP-12*18";
	const char* dbname = "homework";
	MYSQL* mysql;
	MYSQL_RES* result;
	MYSQL_ROW  row;

	/* 初始化 mysql 变量，失败返回NULL */
	if ((mysql = mysql_init(NULL)) == NULL) {
		cout << "mysql_init failed" << endl;
		return -1;
	}

	/* 连接数据库，失败返回NULL
		1、mysqld没运行
		2、没有指定名称的数据库存在 */
	if (mysql_real_connect(mysql, dbserver, dbuser, dbpasswd, dbname, 0, NULL, 0) == NULL) {
		cout << "mysql_real_connect failed(" << mysql_error(mysql) << ")" << endl;
		return -1;
	}

	/* 设置字符集，否则读出的字符乱码 */
	mysql_set_character_set(mysql, "gbk");

	/* -----------------------------
		  进行第一次查询 - Begin
	   -----------------------------*/
	   /* 查询命令：
		  select * from view_student_oop limit 10
		  含义：表示查询 view_student_oop 表的所有记录，每条记录按原始顺序显示所有字段
				limit 10 表示取前10条记录，如果去掉，则显示全部记录（后续不再重复说明）
		  返回值：成功返回0，不成功非0
		  不成功的常见可能性：
			1、查询字符串存在语法错误
			2、查询不存在的数据表 */
	string term, cno_list;
	// 1. 读取配置
	term = set.db_curr_term;
	cno_list = set.db_cno_list;
	stringstream ss;
	ss << "call proc_hwapp_get_stulist_from_view_student_cno('"
		<< term << "','"      // 填入学期
		<< cno_list           // 填入课号列表
		<< "','sno',NULL)";   // 后面两个参数固定写死即可

	// 3. 执行
	
	if (mysql_query(mysql, ss.str().c_str())) {
		cout << "mysql_query failed(" << mysql_error(mysql) << ")" << endl;
		return -1;
	}

	/* 将查询结果存储起来，出现错误则返回NULL
		注意：查询结果为NULL，不会返回NULL */
	if ((result = mysql_store_result(mysql)) == NULL) {
		cout << "mysql_store_result failed" << endl;
		return -1;
	}
	/* 循环读取所有满足条件的记录
	   1、homework数据库的student表结构及数据如下：
		   view_student_oop 表的基本结构如下，共14个字段
		   +------------------+------------+------+-----+---------------------+-------+
		   | Field            | Type       | Null | Key | Default             | Extra |
		   +------------------+------------+------+-----+---------------------+-------+
		   | stu_term         | char(11)   | NO   |     |                     |       | 学期
		   | stu_grade        | char(4)    | NO   |     |                     |       | 年级
		   | stu_no           | char(8)    | NO   |     |                     |       | 学号
		   | stu_name         | char(32)   | NO   |     |                     |       | 姓名
		   | stu_sex          | varchar(1) | NO   |     |                     |       | 性别
		   | stu_school_fname | char(64)   | NO   |     |                     |       | 学院全称
		   | stu_school_sname | char(16)   | NO   |     |                     |       | 学院简称
		   | stu_class_fname  | char(64)   | NO   |     |                     |       | 专业全称
		   | stu_class_sname  | char(16)   | NO   |     |                     |       | 专业简称
		   | stu_userlevel    | char(1)    | NO   |     |                     |       | 用户级别
		   | stu_enable       | varchar(1) | NO   |     |                     |       | 是否允许登录
		   | stu_add_date     | datetime   | NO   |     | 0000-00-00 00:00:00 |       | 加入系统时间
		   | stu_cno          | char(16)   | YES  |     | NULL                |       | 课号
		   | stu_cno_is_del   | varchar(1) | NO   |     |                     |       | 是否退课
		   +------------------+------------+------+-----+---------------------+-------+
	   2、mysql_fetch_row(result)返回的row是一个char型指针数组，元素个数为查询结果的字段数+1，本例中，row[0]~row[13]有内容，row[14]为NULL
	   3、row的排列顺序与select返回的列顺序相同，本例：
		   row[0]  <=> stu_term
		   ...
		   row[13] <=> stu_cno_is_del
		   row[14] <=> NULL
	   4、不论数据库中是什么类型，C中都当作是字符串来进行处理，如果有必要，需要自己进行转换
	   5、根据自己的需要组织输出格式，比如加边框线等 */
	while ((row = mysql_fetch_row(result)) != NULL) {
		student s;
		s.class_no = row[10];
		s.id = row[1];
		s.name = row[2];
		stulist.push_back(s);
	}

	/* 释放result，否则会丢失内存 */
	mysql_free_result(result);
	return 0;
}
int read_nodatabase_name_list(vector<student>& stulist,string filename)
{
	ifstream in;
	in.open(filename, ios::in | ios::binary);
	if (!in.is_open())
	{
		cout << "打开文件" << filename << "失败" << endl;
		return -1;
	}
	for (; !in.eof();)
	{
		student s;
		in >> s.class_no >> s.id >> s.name;
		if (s.class_no[0] != 0 && s.class_no[0] != '#')
			stulist.push_back(s);
	}
	return 0;
}
int read_stulist(database_setting& set, vector<hw_check_cfg>& mycfg, vector<student>&stulist)
{
	string name_list = mycfg.at(0).name_list;
	if (name_list == "database")
	{
		connectSQL(set,stulist);
	}
	else
	{
		read_nodatabase_name_list(stulist, name_list);
	}
	return 0;
}
void PrintLog(int i,int success_num,const student &stu,string stu_exe_name,string start_time)
{
	string end_time = GetTimeStr();
	cout << end_time << " 学生答案生成情况" << endl;
	cout << "======================================================================" << endl;
	cout << "序号：" << i + 1 << " 学号：" << stu.id << " / 姓名：" << stu.name << " / 课号： " << stu.class_no << endl;
	if (stu.results.at(0) == -1)
	{
		cout << "EXE文件：" << stu_exe_name << "不存在" << endl;
		cout << "======================================================================" << endl;
		cout << endl;
		return;
	}
	cout << "测试运行情况：正确运行=" << success_num << endl;
	cout << "逐项正确性：";
	int right_num = 0;
	for (int i = 0; i < signed(stu.results.size()); i++)
	{
		cout << stu.results.at(i);
		if (stu.results.at(i))
			right_num++;
	}
	cout << endl;
	cout << "tc正确项数：" << right_num << endl;
	cout << "时间：" << start_time << " - " << end_time<<endl;
	cout << "======================================================================" << endl;
	cout << endl;
}
int popen(hw_check_cfg &mycfg, vector<student>&stulist)
{
	string exe_style = mycfg.exe_style;
	string stu_exe_path;
	string stu_exe_name = mycfg.stu_exe_name;
	string demo_exe_path=mycfg.demo_exe_name;
	string cmd_style = mycfg.cmd_style;
	if (cmd_style == "normal")
	{
		st_CheckExec demo_execute = { demo_exe_path, demo_exe_path, mycfg.max_output_len, mycfg.timeout };
		vector<string>demo_output;
		for (int k = mycfg.items_begin; k <= mycfg.items_end; k++)
		{
			st_CheckExec demo_execute = { demo_exe_path, demo_exe_path, mycfg.max_output_len, mycfg.timeout };
			demo_execute.running();
			demo_output.push_back(demo_execute.msg.str());
		}
		if (exe_style != "none")
		{

			for (int m = 0; m < signed(stulist.size()); m++)
			{
				if (exe_style == "single")
				{
					stu_exe_path = mycfg.single_exe_dirname + "\\" + stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + mycfg.stu_exe_name;
				}
				else if (exe_style == "multi")
				{
					stu_exe_path = mycfg.multi_exe_main_dirname + "\\" + stulist.at(m).id + "-" + stulist.at(m).class_no + "\\" + mycfg.multi_exe_sub_dirname + "\\" + mycfg.stu_exe_name;
				}
				string start_time = GetTimeStr();
				int success_num = 0;
				if (!IsFileExist(stu_exe_path))
				{
					// 处理文件不存在的情况
					for (int i = 0; i < mycfg.items_num; i++) {
						stulist[m].results.push_back(-1);
					}
					PrintLog(m, success_num, stulist[m], stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + stu_exe_name, start_time);
					continue;
				}
				int correct=0;
				for (int k = mycfg.items_begin; k <= mycfg.items_end; k++)
				{
					st_CheckExec stu_execute = { stu_exe_path, stu_exe_name, mycfg.max_output_len, mycfg.timeout };
					stu_execute.running();
					CheckExec_Errno eno = stu_execute.get_errno();
					stulist[m].status_counts[(int)eno]++;
					if (stu_execute.get_errno() == CheckExec_Errno::ok)
						success_num++;
					int is_correct = txt_comp_tools(demo_output.at(k - mycfg.items_begin), stu_execute.msg.str(), mycfg);
					correct += is_correct;
					stulist.at(m).results.push_back(is_correct);
				}
				PrintLog(m, success_num, stulist[m], stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + stu_exe_name, start_time);
				stulist.at(m).tc_passed_count = correct;
			}
		}
	}
	else if (cmd_style == "pipe")
	{
		string getinputdata_path = mycfg.pipe_get_input_data_exe_name;
		string pipe_data_file = mycfg.pipe_data_file;
		vector<string>demo_output;
		for (int k = mycfg.items_begin; k <= mycfg.items_end; k++)
		{
			st_CheckExec demo_execute = { getinputdata_path + " " + pipe_data_file + " " + (mycfg.item_gname.at(k).at(0) == '[' ? "" : "[") + mycfg.item_gname.at(k) + (mycfg.item_gname.at(k).back() == ']' ? "" : "]")+ "|" + demo_exe_path , demo_exe_path, mycfg.max_output_len, mycfg.timeout };
			demo_execute.running();
			demo_output.push_back(demo_execute.msg.str());
		}
		if (exe_style != "none")
		{

			for (int m = 0; m < signed(stulist.size()); m++)
			{
				if (exe_style == "single")
				{
					stu_exe_path = mycfg.single_exe_dirname + "\\" + stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + mycfg.stu_exe_name;
				}
				else if (exe_style == "multi")
				{
					stu_exe_path = mycfg.multi_exe_main_dirname + "\\" + stulist.at(m).id + "-" + stulist.at(m).class_no + "\\" + mycfg.multi_exe_sub_dirname + "\\" + mycfg.stu_exe_name;
				}
				string start_time = GetTimeStr();
				int success_num = 0;
				if (!IsFileExist(stu_exe_path))
				{
					// 处理文件不存在的情况
					for (int i = 0; i < mycfg.items_num; i++) {
						stulist[m].results.push_back(-1);
					}
					PrintLog(m, success_num, stulist[m], stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + stu_exe_name, start_time);
					continue;
				}
				int correct=0;
				for (int k = mycfg.items_begin; k <= mycfg.items_end; k++)
				{
					st_CheckExec stu_execute = { getinputdata_path + " " + pipe_data_file +" " + (mycfg.item_gname.at(k).at(0) == '[' ? "" : "[") + mycfg.item_gname.at(k) + (mycfg.item_gname.at(k).back() == ']' ? "" : "]") + "|" + stu_exe_path , stu_exe_name, mycfg.max_output_len, mycfg.timeout };
					stu_execute.running();
					CheckExec_Errno eno = stu_execute.get_errno();
					stulist[m].status_counts[(int)eno]++;
					if (stu_execute.get_errno() == CheckExec_Errno::ok)
						success_num++;
					int is_correct = txt_comp_tools(demo_output.at(k - mycfg.items_begin), stu_execute.msg.str(), mycfg);
					correct += is_correct;
					stulist.at(m).results.push_back(is_correct);
					
				}
				PrintLog(m, success_num, stulist[m], stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + stu_exe_name, start_time);
				stulist.at(m).tc_passed_count = correct;
			}
		}
		
		
	}
	else if (cmd_style == "redirection")
	{
		string redirection_data_dirname = mycfg.redirection_data_dirname;
		vector<string>demo_output;
		for (int k = mycfg.items_begin; k <= mycfg.items_end; k++)
		{
			st_CheckExec demo_execute = { demo_exe_path + " < " + redirection_data_dirname + "\\" + mycfg.item_fname.at(k), demo_exe_path, mycfg.max_output_len, mycfg.timeout };
			demo_execute.running();
			demo_output.push_back(demo_execute.msg.str());
		}
		if (exe_style != "none")
		{

			for (int m = 0; m < signed(stulist.size()); m++)
			{
				if (exe_style == "single")
				{
					stu_exe_path = mycfg.single_exe_dirname + "\\" + stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + mycfg.stu_exe_name;
				}
				else if (exe_style == "multi")
				{
					stu_exe_path = mycfg.multi_exe_main_dirname + "\\" + stulist.at(m).id + "-" + stulist.at(m).class_no + "\\" + mycfg.multi_exe_sub_dirname + "\\" + mycfg.stu_exe_name;
				}
				string start_time = GetTimeStr();
				int success_num = 0;
				if (!IsFileExist(stu_exe_path))
				{
					// 处理文件不存在的情况
					for (int i = 0; i < mycfg.items_num; i++) {
						stulist[m].results.push_back(-1);
					}
					PrintLog(m, success_num, stulist[m], stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + stu_exe_name, start_time);
					continue;
				}
				int correct = 0;
				for (int k = mycfg.items_begin; k <= mycfg.items_end; k++)
				{
					st_CheckExec stu_execute = { stu_exe_path + " < " + redirection_data_dirname + " " + (mycfg.item_fname.at(k).at(0) == '[' ? "" : "[") + mycfg.item_fname.at(k) + (mycfg.item_fname.at(k).back() == ']' ? "" : "]"), stu_exe_path, mycfg.max_output_len, mycfg.timeout };
					stu_execute.running();
					CheckExec_Errno eno = stu_execute.get_errno();
					stulist[m].status_counts[(int)eno]++;
					if (stu_execute.get_errno() == CheckExec_Errno::ok)
						success_num++;
					int is_correct = txt_comp_tools(demo_output.at(k - mycfg.items_begin), stu_execute.msg.str(), mycfg);
					correct += is_correct;
					stulist.at(m).results.push_back(is_correct);

				}
				PrintLog(m, success_num, stulist[m], stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + stu_exe_name, start_time);
				stulist.at(m).tc_passed_count = correct;
			}
		}
	}
	else if (cmd_style == "main_with_arguments")
	{
		string parameter;
		
		vector<string>demo_output;
		for (int k = mycfg.items_begin; k <= mycfg.items_end; k++)
		{
			st_CheckExec demo_execute = { demo_exe_path +" "+ mycfg.item_args.at(k), demo_exe_path, mycfg.max_output_len, mycfg.timeout};
			demo_execute.running();
			demo_output.push_back(demo_execute.msg.str());
		}
		if (exe_style != "none")
		{

			for (int m = 0; m < signed(stulist.size()); m++)
			{
				if (exe_style == "single")
				{
					stu_exe_path = mycfg.single_exe_dirname + "\\" + stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + mycfg.stu_exe_name;
				}
				else if (exe_style == "multi")
				{
					stu_exe_path = mycfg.multi_exe_main_dirname + "\\" + stulist.at(m).id + "-" + stulist.at(m).class_no + "\\" + mycfg.multi_exe_sub_dirname + "\\" + mycfg.stu_exe_name;
				}
				string start_time = GetTimeStr();
				int success_num = 0;
				if (!IsFileExist(stu_exe_path))
				{
					// 处理文件不存在的情况
					for (int i = 0; i < mycfg.items_num; i++) {
						stulist[m].results.push_back(-1);
					}
					PrintLog(m, success_num, stulist[m], stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + stu_exe_name, start_time);
					continue;
				}
				int correct = 0;
				for (int k = mycfg.items_begin; k <= mycfg.items_end; k++)
				{
					st_CheckExec stu_execute = { stu_exe_path + " " + mycfg.item_args.at(k), stu_exe_name, mycfg.max_output_len, mycfg.timeout };
					stu_execute.running();
					CheckExec_Errno eno = stu_execute.get_errno();
					stulist[m].status_counts[(int)eno]++;
					if (stu_execute.get_errno() == CheckExec_Errno::ok)
						success_num++;
					int is_correct = txt_comp_tools(demo_output.at(k - mycfg.items_begin), stu_execute.msg.str(), mycfg);
					correct += is_correct;
					stulist.at(m).results.push_back(is_correct);
				}
				PrintLog(m, success_num, stulist[m], stulist.at(m).id + "-" + stulist.at(m).class_no + "-" + stu_exe_name, start_time);
				stulist.at(m).tc_passed_count = correct;
			}
		}
	}

	return 0;
}
void SaveToExcel(const vector<student>& stulist, const hw_check_cfg& mycfg,string start_time)
{
	// 实现写文件逻辑
	string namelist_tag = (mycfg.name_list == "database" ? "database" : "txt");
	string filename = "check-result-2453172-" + GetTimeStr2() + "-" + mycfg.exe_style + "-" + mycfg.cmd_style + "-" + namelist_tag + "-" + mycfg.stu_exe_name + ".xls";
	ofstream out;
	out.open(filename, ios::out);
	if (!out.is_open()) {
		cout << "错误：无法创建结果文件 " << filename << endl;
		return;
	}
	out<<"exe_style" << "\t" << mycfg.exe_style << endl;
	out << "cmd_style" << "\t" << mycfg.cmd_style << endl;
	out << "name_list" << "\t" << mycfg.name_list << endl;
	out << "stu_exe_name" << "\t" << mycfg.stu_exe_name << endl;
	out << "start_time" << "\t" << start_time << endl<<endl;
	out << "序号\t课号\t学号\t姓名\t正确运行\t定时器创建失败\t管道方式打开失败\t启动定时器失败\t超时\t超过输出上限\t死循环\tTC通过总数";
	if (mycfg.cmd_style == "pipe")
	{
		for (int k = mycfg.items_begin; k <= mycfg.items_end; k++) {
			string col_name = (mycfg.item_gname.at(k).at(0) == '[' ? "" : "[") + mycfg.item_gname.at(k) + (mycfg.item_gname.at(k).back() == ']' ? "" : "]");
			out << "\t" << col_name;
		}
	}
	else if (mycfg.cmd_style == "redirection")
	{
		for (int k = mycfg.items_begin; k <= mycfg.items_end; k++) {
			string col_name = (mycfg.item_fname.at(k).at(0) == '[' ? "" : "[") + mycfg.item_fname.at(k) + (mycfg.item_fname.at(k).back() == ']' ? "" : "]");
			out << "\t" << col_name;
		}
	}
	else if (mycfg.cmd_style == "main_with_arguments")
	{
		for (int k = mycfg.items_begin; k <= mycfg.items_end; k++) {
			string col_name = mycfg.item_args.at(k);
			out << "\t" << col_name;
		}
	}
	else
	{
		for (int k = mycfg.items_begin; k <= mycfg.items_end; k++) {
			string col_name = "test_" + to_string(k);
			out << "\t" << col_name;
		}
	}
	out << endl;
	int index = 1;
	for (const auto& stu : stulist) {
		out << index++ << "\t"
			<< "=text(\"" << stu.class_no << "\", \"#\")" << "\t"
			<< stu.id << "\t"
			<< stu.name;
		for (int i = 0; i < int(CheckExec_Errno::max); i++)
		{
			if (stu.results[0] != -1)
			{
				out << "\t" << stu.status_counts[i];
			}
			else
			{
				out << "\t" <<"/";
			}
		}
		out << "\t" << stu.tc_passed_count ;


		// 写入每个测试点的结果
		for (int res : stu.results) {
			if (res > 0)
			{
				out << "\t" << res;
			}
			else
			{
				out << "\t" << 0;
			}
		}
		out << endl;
	}

	out.close();
	cout << "======================================================================" << endl;
	cout << "结果文件已生成：" << filename << endl;
}
void print_hw_check_cfg(const vector<string>&groups,const string& group_name, const vector<hw_check_cfg>& mycfg,const int g,const database_setting setting) {
	hw_check_cfg cfg = mycfg.at(g);
	cout << "====================================================================================================" << endl
		<< group_name << "配置信息如下：" << endl
		<< "===================================================================================================="<<endl;
	if (cfg.name_list == "database")
	{
		cout << "[数据库]：" << endl;
		cout << left << setw(13) << "\tdb_host" << "=" << setting.db_host << endl;
		cout << left << setw(13) << "\tdb_port" << "=" << setting.db_port << endl;
		cout << left << setw(13) << "\tdb_name" << "=" << setting.db_name << endl;
		cout << left << setw(13) << "\tdb_username" << "=" << setting.db_username << endl;
		cout << left << setw(13) << "\tdb_curr_term" << "=" << setting.db_curr_term << endl;
		cout << left << setw(13) << "\tdb_cno_list" << "=" << setting.db_cno_list << endl;
		cout << endl;
	}
	if (!cfg.include.empty())
	{
		int g = 0;
		for (g = 0; g < signed(groups.size()); g++)
		{
			if (cfg.include == groups.at(g))
			{
				break;
			}
		}
		if (g == groups.size())
		{
			return;
		}
		g--;
		print_hw_check_cfg(groups, cfg.include, mycfg, g, setting);
	}
	
	cout << group_name<<":" << endl;
	cout <<left<<setw(29)<< "\texe_style" <<"=" << cfg.exe_style << endl;
	cout << left << setw(29) << "\tname_list" << "=" << cfg.name_list << endl;
	if (cfg.exe_style == "single")
	{
		cout << left << setw(29) << "\tsingle_exe_dirname" << "=" << cfg.single_exe_dirname << endl;
	}
	else if (cfg.exe_style == "multi")
	{
		cout << left << setw(29) << "\tmulti_exe_main_dirname" << "=" << cfg.multi_exe_main_dirname << endl;
		cout << left << setw(29) << "\tmulti_exe_sub_dirname" << "=" << cfg.multi_exe_sub_dirname << endl;
	}
	cout << left << setw(29) << "\tstu_exe_name" << "=" << cfg.stu_exe_name << endl;
	cout << left << setw(29) << "\tdemo_exe_name" << "=" << cfg.demo_exe_name << endl;
	cout << left << setw(29) << "\tcmd_style" << "=" << cfg.cmd_style << endl;
	if (cfg.cmd_style == "pipe")
	{
		cout << left << setw(29) << "\tpipe_get_input_data_exe_name" << "=" << cfg.pipe_get_input_data_exe_name << endl;
		cout << left << setw(29) << "\tpipe_data_file" << "=" << cfg.pipe_data_file << endl;
	}
	else if (cfg.cmd_style == "redirection")
	{
		cout << left << setw(29) << "\tredirection_data_dirname" << "=" << cfg.redirection_data_dirname << endl;
	}
	cout << left << setw(29) << "\ttimeout" << "=" << cfg.timeout << endl;
	cout << left << setw(29) << "\tmax_output_len" << "=" << cfg.max_output_len << endl<<endl;
	cout << left << setw(29) << "\ttc_trim" << "=" << cfg.tc_trim << endl;
	cout << left << setw(29) << "\ttc_lineskip" << "=" << cfg.tc_lineskip << endl;
	cout << left << setw(29) << "\ttc_lineoffset" << "=" << cfg.tc_lineoffset << endl;
	cout << left << setw(29) << "\ttc_ignoreblank" << "=" << cfg.tc_ignoreblank << endl;
	cout << left << setw(29) << "\ttc_not_ignore_linefeed" << "=" << cfg.tc_not_ignore_linefeed << endl;
	cout << left << setw(29) << "\ttc_maxdiff" << "=" << cfg.tc_maxdiff << endl;
	cout << left << setw(29) << "\ttc_maxline" << "=" << cfg.tc_maxline << endl;
	cout << left << setw(29) << "\ttc_display" << "=" << cfg.tc_display << endl<<endl;
	cout << left << setw(29) << "\titems_num" << "=" << cfg.items_num << endl;
	cout << left << setw(29) << "\titems_begin" << "=" << cfg.items_begin << endl;
	cout << left << setw(29) << "\titems_end" << "=" << cfg.items_end << endl;

	// 打印vector<string>类型的成员
	if (cfg.cmd_style == "pipe")
	{
		// 从 1 开始，因为 vec[0] 是空的
		for (size_t k = 1; k < cfg.item_gname.size(); ++k)
		{
			string val = cfg.item_gname[k];

			// 只有当这一项有值（或者是 UNSET_MARK 这种特殊标记）才打印
			// 如果是空字符串，通常意味着没配置，可以跳过不打，或者打出来方便检查
			if (val.empty() || val == "###UNSET###") continue;

			// 标签直接用 k
			cout << left << setw(29) << "\titem_name_" + to_string(k);

			// 值直接用 val
			cout << "=" << (!val.empty() && val.at(0) == '[' ? "" : "[") << val << (!val.empty() && val.back() == ']' ? "" : "]") << endl;
		}
		cout << endl;
	}
	else if (cfg.cmd_style == "redirection")
	{
		for (size_t k = 1; k < cfg.item_fname.size(); ++k)
		{
			string val = cfg.item_fname[k];

			// 只有当这一项有值（或者是 UNSET_MARK 这种特殊标记）才打印
			// 如果是空字符串，通常意味着没配置，可以跳过不打，或者打出来方便检查
			if (val.empty() || val == "###UNSET###") continue;

			// 标签直接用 k
			cout << left << setw(29) << "\titem_name_" + to_string(k);

			// 值直接用 val
			cout << "=" << (!val.empty() && val.at(0) == '[' ? "" : "[") << val << (!val.empty() && val.back() == ']' ? "" : "]") << endl;
		}
		cout << endl;
	}
	else if (cfg.cmd_style == "main_with_arguments")
	{
		for (size_t k = 1; k < cfg.item_args.size(); ++k)
		{
			string val = cfg.item_args[k];

			// 只有当这一项有值（或者是 UNSET_MARK 这种特殊标记）才打印
			// 如果是空字符串，通常意味着没配置，可以跳过不打，或者打出来方便检查
			if (val.empty() || val == "###UNSET###") continue;

			// 标签直接用 k
			cout << left << setw(29) << "\titem_name_" + to_string(k);

			// 值直接用 val
			cout << "=" << (!val.empty() && val.at(0) == '[' ? "" : "[") << val << (!val.empty() && val.back() == ']' ? "" : "]") << endl;
		}
		cout << endl;
	}
	cout << "====================================================================================================" << endl;
}
bool CheckConfigValidity(const hw_check_cfg& cfg)
{
	bool is_ok = true;
	bool has_printed_header = false; // 标记是否打印过标题
	string err_header = "[--严重错误--] 配置文件存在下列的错误： ";
	// === 1. 基础逻辑范围检查 ===
	if (cfg.items_num < 1 || cfg.items_num > 1024) {
		if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
		cout << "items_num[" << cfg.items_num << "]最小为1" << endl;
		is_ok = false;
	}
	if (cfg.items_begin < 1 || cfg.items_begin > cfg.items_num) {
		if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
		cout <<  "items_begin[" << cfg.items_begin << "]最小为1" << endl;
		is_ok = false;
	}
	if (cfg.items_end < 1 || cfg.items_end > cfg.items_num) {
		if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
		cout <<  "items_end[" << cfg.items_end << "]最小为1" << endl;
		is_ok = false;
	}
	if (cfg.items_end < cfg.items_begin || cfg.items_end > cfg.items_num) {
		if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
		cout << "items_end["<< cfg.items_end<<"] > items_num["<< cfg.items_begin<<"]" << endl;
		is_ok = false;
	}

	// === 2. 检查 Demo EXE ===
	// 只有当 exe_style != none 时才强制检查？通常 demo 总是需要的
	if (cfg.exe_style != "none" && !IsFileExist(cfg.demo_exe_name)) {
		if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
		cout <<  "demo_exe_name 指定的文件[ " << cfg.demo_exe_name <<"]不存在." << endl;
		is_ok = false;
	}

	// === 3. 检查 exe_style 相关目录 ===
	if (cfg.exe_style == "single") {
		if (!CheckDirExist(cfg.single_exe_dirname)) {
			if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
			cout <<  "single_exe_dirname 指定的目录[ " << cfg.single_exe_dirname <<"]不存在." << endl;
			is_ok = false;
		}
	}
	else if (cfg.exe_style == "multi") {
		if (!CheckDirExist(cfg.multi_exe_main_dirname)) {
			if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
			cout <<"multi_exe_main_dirname 指定的目录[ " << cfg.multi_exe_main_dirname << "]不存在." << endl;
			is_ok = false;
		}
	}

	// === 4. 核心：根据 cmd_style 检查依赖 ===

	if (cfg.cmd_style == "pipe")
	{
		// 4.1 检查工具 exe
		if (!IsFileExist(cfg.pipe_get_input_data_exe_name)) {
			if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
			cout <<  "pipe_get_input_data_exe_name 指定的文件[" << cfg.pipe_get_input_data_exe_name << "]不存在." << endl;
			is_ok = false;
		}

		// 4.2 检查数据文件
		if (!IsFileExist(cfg.pipe_data_file)) {
			if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
			cout <<  "pipe_data_file 指定的文件[" << cfg.pipe_data_file << "]不存在." << endl;
			is_ok = false;
		}

		// 4.3 检查 item_gname 连续性 (items_begin ~ items_end)
		// 注意：下标用 j-1
		for (int j = cfg.items_begin; j <= cfg.items_end; j++) {
			// 检查越界
			if (j >= signed(cfg.item_gname.size())) {
				if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
				cout <<  "items_end["<<cfg.items_end<<"] > items_num["<<cfg.items_num <<"]" << endl; 
				is_ok = false;
				break;
			}

			// 检查内容
			string val = cfg.item_gname[j];
			if (val == UNSET_MARK || val.empty()) {
				if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
				cout << "pipe方式的配置项[item_gname_"<<j<<"]不存在"  << endl;
				is_ok = false;
			}
		}
	}
	else if (cfg.cmd_style == "redirection")
	{
		// 4.4 检查数据目录
		if (!CheckDirExist(cfg.redirection_data_dirname)) {
			if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
			cout << "redirection_data_dirname 指定的目录[" << cfg.redirection_data_dirname << "]不存在" << endl;
			is_ok = false;
		}

		// 4.5 检查 item_fname 连续性及文件存在性
		string base_dir = EnsurePathSlash(cfg.redirection_data_dirname); // 处理斜杠

		for (int j = cfg.items_begin; j <= cfg.items_end; j++) {
			if (j >= signed(cfg.item_fname.size())) {
				if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
				cout << "items_end[" << cfg.items_end << "] > items_num[" << cfg.items_num << "]" << endl;
				is_ok = false; 
				break;
			}

			string fname = cfg.item_fname[j];
			if (fname == UNSET_MARK || fname.empty()) {
				if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
				cout  << "redirection方式的配置项[item_fname_" << j << "]不存在" << endl;
				is_ok = false;
			}
			else {
				// 检查具体文件是否存在
				string full_path = base_dir + fname;
				if (!IsFileExist(full_path)) {
					if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
					cout  << "redirection方式：数据文件[" << full_path << "]不存在" << endl;
					is_ok = false;
				}
			}
		}
	}
	else if (cfg.cmd_style == "main_with_arguments")
	{
		// 4.6 检查 item_args 连续性
		for (int j = cfg.items_begin; j <= cfg.items_end; j++) {
			if (j  >= signed(cfg.item_args.size())) {
				if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
				cout << "items_end[" << cfg.items_end << "] > items_num[" << cfg.items_num << "]" << endl;
				is_ok = false; 
				break;
			}

			// 仅仅检查是否为 UNSET_MARK，空字符串是合法的！
			if (cfg.item_args[j] == UNSET_MARK) {
				if (!has_printed_header) { cout << err_header << endl; has_printed_header = true; }
				cout  << "main_with_arguments方式的配置项[item_args_" << j << "]不存在" << endl;
				is_ok = false;
			}
		}
	}

	return is_ok;
}
/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
int main(int argc, char** argv)
{
	string start_time = GetTimeStr2();
	const string loglevel_define[] = { "warn", "info", "debug", "trace", ""};

	args_analyse_tools args[] = {
		args_analyse_tools("--help",		   ST_EXTARGS_TYPE::boolean, 0, false),
		args_analyse_tools("--debug",		   ST_EXTARGS_TYPE::str_with_set_default, 1, 0, loglevel_define),
		args_analyse_tools("--checkname",	   ST_EXTARGS_TYPE::str, 1, string("")),
		args_analyse_tools("--checkcfg_only", ST_EXTARGS_TYPE::boolean, 0, false),
		args_analyse_tools("--cfgfile",	   ST_EXTARGS_TYPE::str, 1, string("hw_check_exe.cfg")),
		args_analyse_tools()  //最后一个，用于结束
	};
	if (argc == 1)
	{
		usage(argv[0]);
		return 0;
	}
	int cur_argc;
	if ((cur_argc = args_analyse_process(argc, argv, args, 0)) < 0)
	{
		usage(argv[0]);
		return -1;
	}
	// 4. 处理 --help
	if (args[0].existed()) { // 0 对应 --help
		usage(argv[0]);
		args_analyse_print(args); // 打印详细帮助
		return 0; // 打印完直接退出，不跑后面的逻辑
	}
	string checkname = args[2].get_string();        // 获取 --checkname 的值
	bool checkcfg_only = args[3].existed();         // 获取 --checkcfg_only 是否存在
	string cfgfile = args[4].get_string();          // 获取配置文件名

	database_setting set;
	vector<hw_check_cfg>mycfg;
	vector<string>groups;
	if (cfgfile.empty())
	{
		readconfig_hw_cfg(set, mycfg, groups);
	}
	else
	{
		readconfig_hw_cfg(set, mycfg, groups, cfgfile);
	}
	int g = 0;
	for (g = 0; g < signed(groups.size()); g++)
	{
		if (checkname == groups.at(g))
		{
			break;
		}
	}
	if (g == groups.size())
	{
		cout <<endl<< "[--严重错误--] 配置文件[hw_check_exe.cfg]中的组[" << checkname << "]不存在/为空" << endl;
		return -1;
	}
	g--;
	if (mycfg.at(g).stu_exe_name.empty())
	{
		cout << endl << "[--严重错误--] 配置文件[hw_check_exe.cfg]中的组[" << checkname << "]不存在/为空" << endl;
		return -1;
	}
	
	bool all_config_ok = true;
	

	// 如果只是检查配置，直接退出
	if (checkcfg_only) {
		print_hw_check_cfg(groups, checkname, mycfg, g, set);
		if (!CheckConfigValidity(mycfg.at(g))) {
			all_config_ok = false;
		}
		if (!all_config_ok) {
			return -1;
		}
		return 0;
	}
	if (!CheckConfigValidity(mycfg.at(g))) {
		all_config_ok = false;
	}
	if (!all_config_ok) {
		return -1;
	}
	vector<student>stulist;
	read_stulist(set, mycfg, stulist);

	popen(mycfg.at(g), stulist);
	if (mycfg.at(g).exe_style != "none")
	{
		SaveToExcel(stulist, mycfg.at(g), start_time);
	}
	else
	{
		cout << "测试demo完毕！" << endl;
	}
	return 0;
}

