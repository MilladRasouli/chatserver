#include <iostream>
#include <boost\asio.hpp>
#include <array>
#include <memory>

class ser_socket {
	using io_context = boost::asio::io_context;
	using tcp_sok = boost::asio::ip::tcp::socket;
	using tcp_act = boost::asio::ip::tcp::acceptor;
	
	std::unique_ptr<io_context> io_{ std::make_unique<io_context>() };
	std::unique_ptr<tcp_sok> sok{};
	std::unique_ptr<tcp_act> act{};

	std::array<char,200> rcv;

	std::string msg{ "Hello World from socket.\r\n" };

	auto write_handler(const boost::system::error_code& err, std::size_t bytes_transferred) ->void {

		if (err)
		{
			std::cout << "write error :" << err.value() << " : " << err.message();
			return;
		}
	}
	auto read_handler(const boost::system::error_code& err, std::size_t bytes_transferred) ->void {

		if (err)
		{
			std::cout << "read error :" << err.value() << " : " << err.message();
			return;
		}
		for (auto i{ 0 }; i < bytes_transferred; ++i)
		{
			std::cout << rcv[i];
		}
		std::cout << std::endl;
	}
public:

	ser_socket(uint32_t port) :sok{ std::make_unique< tcp_sok >(io_)} ,
		act{ std::make_unique< tcp_act >( io_, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)) }
	{
		sok->async_read_some(boost::asio::buffer(rcv), std::bind(&ser_socket::read_handler,
			this,std::placeholders::_1,std::placeholders::_2));

		sok->async_write_some(boost::asio::buffer(msg),
			std::bind(&ser_socket::write_handler,this,std::placeholders::_1,std::placeholders::_2));

	}

	auto start() ->void
	{
		io_->run();
	}
	auto acceptor_handler() ->void {
		act->accept();

	}
};

int main()
{
	ser_socket ser{ 1000 };
	
	ser.acceptor_handler();
	
	ser.start();



	exit(0);
	return 0;
}

