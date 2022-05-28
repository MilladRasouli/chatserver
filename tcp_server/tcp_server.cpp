#include <iostream>
#include <boost\asio.hpp>


int main()
{
	boost::asio::io_context io_;
	boost::asio::ip::tcp::socket sok(io_);
	boost::asio::ip::tcp::acceptor act(io_,
		boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(),1000));
	act.accept(sok);

	boost::asio::write(sok,boost::asio::buffer("Hello World from socket.\r\n"));

	std::cout << "message has sent\n";
	return 0;
}

