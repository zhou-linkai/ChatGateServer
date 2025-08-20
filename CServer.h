#pragma once
#include "const.h"

class CServer : public std::enable_shared_from_this<CServer>
{
public:
	CServer(boost::asio::io_context& ioc, unsigned short& port);
	void Start();
private:
	tcp::acceptor _acceptor;
	// io_context没有拷贝构造和赋值构造函数，只能引用
	net::io_context& _ioc;
	
};

