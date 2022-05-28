#include <iostream>
#include <boost\asio.hpp>

class ser_socket {

public:
	auto write_handler(const boost::system::error_code& err,std::size_t bytes_transferred ) ->void {

		if (err)
		{
			std::cout << "write error :" << err.value() << " : " << err.message();
		}
	}
};

int main()
{
	boost::asio::io_context io_;
	boost::asio::ip::tcp::socket sok(io_);
	boost::asio::ip::tcp::acceptor act(io_,
		boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(),1000));
	act.accept(sok);
	std::string msg{ "Hello World from socket.\r\n" };
	ser_socket ser;


	sok.async_write_some(boost::asio::buffer(msg),
		std::bind(&ser_socket::write_handler,&ser,std::placeholders::_1,std::placeholders::_2));

	Sleep(1000);
	exit(0);
	return 0;
}

