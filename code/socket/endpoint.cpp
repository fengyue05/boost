#include "endpoint.h"
#include <iostream>
#include <boost/asio.hpp>

int client_end_point() {
	std::string raw_ip_address = "127.4.8.1";
	unsigned short port_num = 3333;
	boost::system::error_code errorn;
	boost::asio::ip::address ip_address = boost::asio::ip::make_address(raw_ip_address, errorn);
	if (errorn.value() != 0) {
		std::cout << "Failed to parse the IP address. Error code = " << errorn.value() << " .Message is" << errorn.message();
		return errorn.value();
	}

	// ip地址和端口号绑定在一起
	boost::asio::ip::tcp::endpoint ep(ip_address, port_num);
	return 0;
}

int server_end_point() {
	unsigned short port_num = 3333;
	// 监听任何v6的地址
	boost::asio::ip::address ip_address = boost::asio::ip::address_v6::any();
	boost::asio::ip::tcp::endpoint ep(ip_address, port_num);
	return 0;
}

int create_tcp_socket() {
	// io_context 是事件循环 / I/O 多路复用器的宿主，socket 需要它才能被"监视"并在事件就绪时执行你的回调
	boost::asio::io_context ioc;
	boost::asio::ip::tcp protocol = boost::asio::ip::tcp::v4();
	boost::asio::ip::tcp::socket sock(ioc);
	boost::system::error_code ec;
	// 现在的boost版本socket在创建的时候可以自动的打开,省略sock.open()
	return 0;
}

int create_acceptor_socket() {
	boost::asio::io_context ios;
	unsigned short port_num = 3333;
	// 直接构造端口，服务器只接受ipv4的协议然后把所有的连接转到port_num端口
	boost::asio::ip::tcp::endpoint ep(boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port_num));
	return 0;
}

int bind_acceptor_socket() {
	unsigned short port_num = 3333;
	boost::asio::ip::tcp::endpoint ep(boost::asio::ip::address_v4::any(), port_num);
	boost::asio::io_context ios;
	boost::asio::ip::tcp::acceptor acceptor(ios, ep.protocol());
	boost::system::error_code ec;
	acceptor.bind(ep, ec);
	if (ec.value() != 0) {
		std::cout << "Failed to parse the IP address. Error code = " << ec.value() << " .Message is" << ec.message();
		return ec.value();
	}
	return 0;
}

int connect_to_end() {
	std::string raw_ip_address = "192.168.1.124";
	unsigned short port_num = 3333;
	try {
		boost::asio::ip::tcp::endpoint ep(boost::asio::ip::make_address(raw_ip_address), port_num);
		boost::asio::io_context ios;
		boost::asio::ip::tcp::socket sock(ios, ep.protocol());
		sock.connect(ep);
	}
	catch (boost::system::system_error& e) {
		std::cout << "Error occured Error code = " << e.code() << ".Message:" << e.what();
		return e.code().value();
	}
}

int dns_connect_to_end() {
	std::string host = "Litguidyo.club";
	std::string port_num = "3333";
	boost::asio::io_context ios;
	boost::asio::ip::tcp::resolver resolver(ios);
	try {
		boost::asio::ip::basic_resolver_results iter = resolver.resolve(host, port_num);
		boost::asio::ip::tcp::socket sock(ios);
		boost::asio::connect(sock, iter);
	}
	catch (boost::system::system_error& e) {
		std::cout << "Error occured Error code = " << e.code() << ".Message:" << e.what();
		return e.code().value();
	}
}

int accept_new_connection() {
	const int BACKLOG_SIZE = 30;
	unsigned short port_num = 3333;
	boost::asio::ip::tcp::endpoint ep(boost::asio::ip::address_v4::any(), port_num);
	boost::asio::io_context ios;
	try {
		boost::asio::ip::tcp::acceptor acceptor(ios, ep.protocol());
		acceptor.bind(ep);
		acceptor.listen(BACKLOG_SIZE);
		// 先要创建sock之后再接受
		boost::asio::ip::tcp::socket sock(ios);
		acceptor.accept(sock);
	}
	catch (boost::system::system_error& e) {
		std::cout << "Error occured Error code = " << e.code() << ".Message:" << e.what();
		return e.code().value();
	}
}

int main() {
	std::cout << "Hello world" << std::endl;
	return 0;
}