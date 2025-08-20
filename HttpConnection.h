#pragma once
#include "const.h"
class HttpConnection:public std::enable_shared_from_this<HttpConnection>
{
	friend class LogicSystem;
public:
	HttpConnection(boost::asio::io_context & ioc);
	void Start();
	tcp::socket& GetSocket();
private:
	// 在go，java中，会有超时检测，但cpp中没有，所以手动实现一个
	void CheckDeadline();
	void writeResponse(); // 写相应
	void HandleReq(); // 处理请求

	unsigned char ToHex(unsigned char x);
	unsigned char FromHex(unsigned char x);
	void PreParseGetParam();
	tcp::socket _socket;

	// Beast推荐的动态缓冲区，解析HTTP时可以避免额外拷贝，初始容量8Kib,可自动增长到上限
	beast::flat_buffer _buffer{ 8192 };

	// dynamic_body会让正文根据大小自动分配std::string缓冲
	http::request<http::dynamic_body> _request;
	http::response<http::dynamic_body> _response;
	// 超时计时器，直接构造
	// 构造时服用_socket的执行器，确保I/O在同一线程上执行，免去加锁。
	// 60秒后超时
	net::steady_timer deadline_{
		_socket.get_executor(), std::chrono::seconds(60)
	};

	std::string _get_url;
	std::unordered_map<std::string, std::string> _get_params;

};

