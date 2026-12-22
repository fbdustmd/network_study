#include <iostream>
#include <boost/asio.hpp>
#include <boost/version.hpp>

using namespace std;
namespace asio = boost::asio;

int main () {

    asio::io_context context;
    //??
    
    asio::ip::address ip = asio::ip::make_address("127.0.0.1"); 

    asio::ip::tcp::endpoint ep(ip, 8080);

    cout << "반환된 ip 주소 : " << ep.address().to_string() ;

    cout << "\n"<< "\n" <<"포트 번호 : "<< ep.port()<<"\n\n";

    asio::ip::tcp::acceptor receiver(context);
    //소켓임

    asio::ip::tcp protocol = asio::ip::tcp::v4();

    bool state  = receiver.is_open();

    cout << "소켓 관리용 객체 : ";

    if (!state) 
        cout << "생성 안됨";

    else 
        cout << "생성 완료";


    receiver.open(protocol);

    state  = receiver.is_open();

    cout << "\n"<< "\n"<< "소켓 생성 후 : ";

    if (!state) 
        cout << "생성 안됨";

    else 
        cout << "생성 완료";

    
    boost::system::error_code ec;

    receiver.bind(ep,ec);

    if (ec)
    {
        std::cout << "\n\n" << ec.message();
        return 1;
    }
    else
    {
        std::cout << "\n\n" << "운영체제 소켓에 로컬 endpoint 전달완료";
    }

    asio::ip::tcp::endpoint actual_address = receiver.local_endpoint();

    cout << "\n\n" << "운영체제에 전달된 ip주소 : " << actual_address.address().to_string();

    cout << "\n\n" << "운영체제에 전달된 포드 주소 : " << actual_address.port();

    receiver.listen(5,ec);

     if (ec)
    {
        std::cout << "\n\n" << ec.message();
        return 1;
    }
    else
    {
        std::cout << "\n\n" << "소켓 연결 대기 상태 전환 성공";
        std::cout << "\n\n" << "연결 대기 큐 설정값 : 5";
    }

    asio::ip::tcp::socket connection(context);

    cout << "\n\n" << "클라이언트 소켓과의 연결 대기중입니다.";

    receiver.accept(connection, ec);

    if (ec)
    {
        std::cout << "\n\n" << ec.message();
        return 1;
    }
    else
    {
        std::cout << "\n\n" << "클라이언트 소켓과의 연결 성공.";
    }

    asio::ip::tcp::endpoint local = connection.remote_endpoint();

    cout << "\n\n" << "클라이언트 소켓의 ip 주소 : " << local.address();

    cout << "\n\n" << "클라이언트 소켓의 포트 주소 : " << local.port()<<"\n\n";

    char data[16]{};
    boost::system::error_code read_ec;
    int exit_code = 0;

    while (true) {
        std::size_t n = connection.read_some(asio::buffer(data), read_ec);

        if (!read_ec) {
            cout << "받은 바이트 수: " << n << '\n';
            continue;
        }

        if (read_ec == asio::error::eof) {
            cout << "클라이언트가 정상적으로 송신을 끝냈습니다.\n";

            boost::system::error_code shutdown_ec;
            connection.shutdown(asio::ip::tcp::socket::shutdown_send, shutdown_ec);

            if (shutdown_ec) {
                cout << "서버 송신 종료 요청 실패: " << shutdown_ec.message() << '\n';
                exit_code = 1;
            } else {
                cout << "서버 송신 종료 요청 성공\n";
            }
        } else if (read_ec == asio::error::connection_reset) {
            cout << "연결이 강제로 재설정됐습니다.\n";
            exit_code = 1;
        } else {
            cout << "읽기 실패: " << read_ec.message() << '\n';
            exit_code = 1;
        }

        break;
    }

    boost::system::error_code close_ec;
    connection.close(close_ec);

    if (close_ec) {
        cout << "서버 소켓 닫기 실패: " << close_ec.message() << '\n';
        exit_code = 1;
    } else {
        cout << "서버 소켓 닫기 완료\n";
    }

    return exit_code;
}
    


