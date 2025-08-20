#include "CServer.h"
#include "HttpConnection.h"
#include "AsioIOServicePool.h"
CServer::CServer(boost::asio::io_context& ioc, unsigned short& port):_ioc(ioc), 
	_acceptor(ioc, tcp::endpoint(tcp::v4(), port))
{

}

void CServer::Start() {
	auto self = shared_from_this();
	auto& io_context = AsioIOServicePool::GetInstance()->GetIOService();
	std::shared_ptr<HttpConnection> new_con = std::make_shared<HttpConnection>(io_context);
	_acceptor.async_accept(new_con->GetSocket(), [self, new_con](beast::error_code ec) {
		try {
			// 出错的话放弃这个链接，继续监听其他链接
			if (ec) {
				self->Start();
				return;
			}
			// 没出错, 创建一个链接管理类，管理_socket
			// 由于害怕这个链接类随着Start(）的结束被销毁，所以用智能指针管理
			// 而socket只能引用和右值引用，但是如果引用的话，_socket可能在新的链接到来的时候被其他的_acceptor使用，所以只能使用右值引用
			// 直接移动语义
			//std::make_shared<HttpConnection>(std::move(self->_socket))->Start();
			new_con->Start();
			// 继续接听 
			self->Start();
			}
			catch (std::exception& exp){
				std::cout << "CServer::Start() Exception: " << exp.what() << std::endl;
			}
		});
}
