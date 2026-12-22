    #include <iostream>
    #include <boost/asio.hpp>
    #include <boost/version.hpp>

    using namespace std;
    namespace asio = boost::asio;

    int main () {
        asio::io_context context;

        asio::ip::address ip = asio::ip::make_address("127.0.0.1"); 

        asio::ip::tcp::endpoint ep(ip,8080);

        asio::ip::tcp protocol = asio::ip::tcp::v4();

        asio::ip::tcp::socket client_socket(context);
        
        boost::system::error_code ec;

        client_socket.open(protocol);

        cout << "\n\n" << "연결 대기중입니다."<<"\n\n";

        client_socket.connect(ep, ec);

        if(!ec)
            cout << "연결 성공!";
        
        else{
            cout <<  ec.message();
            return 1;
        }

        //연결 종료 요청 코드 
        char memory[32]{};
        int exit_code = 0;

        cout << "\n\n" << "송신 종료 요청";
        
        boost::system::error_code result;
        client_socket.shutdown(asio::ip::tcp::socket::shutdown_send
        ,result);

        int escape = 1;

        if(!result){
            cout << "\n\n" << "shoutdown 요청 송신 완료";
        }
        else if (result){
            cout << "\n\n" << "shutdonw 요청 송신 실패 : " << result.message();
            escape = 0;
            exit_code = 1;
        }

        while (true) {
            if(escape) ;
            else if (!escape) break;

            boost::system::error_code rs_ec;
            std::size_t n = client_socket.read_some(asio::buffer(memory), rs_ec);

            if (!rs_ec) {
                cout << "받은 바이트 수: " << n << '\n';
                continue;
            }

            if (rs_ec == asio::error::eof) {
                cout << "서버가 정상적으로 송신을 끝냈습니다.\n";
                cout << "클라이언트 송신 종료 요청 성공\n";

            } else if (rs_ec == asio::error::connection_reset) {
                cout << "연결이 강제로 재설정됐습니다.\n";
                exit_code = 1;

            } else {
                cout << "읽기 실패: " << rs_ec.message() << '\n';
                exit_code = 1;
            }

            break;
        }

    boost::system::error_code close_ec;
    client_socket.close(close_ec);

    if (close_ec) {
        cout << "클라이언트 소켓 닫기 실패: " << close_ec.message() << '\n';
        exit_code = 1;
    } else {
        cout << "클라이언트 소켓 닫기 완료\n";
    }

    return exit_code;

        
    } 