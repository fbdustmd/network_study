#include <iostream>
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <string>
#include <vector>
#include <memory>

class Session;

namespace asio = boost::asio;
namespace ssl = boost::asio::ssl;

using tcp = asio::ip::tcp;


class Server {
private:
    asio::io_context& context_;

    tcp::acceptor acceptor_;

    std::vector<std::shared_ptr<Session>> sessions_;

    boost::system::error_code ec;

    tcp::socket connection_;

public:
    // 대기 소켓 생성
    Server(asio::io_context& context, std::string ip) : context_(context), acceptor_(context), connection_(context)
    {
         asio::ip::address server_ip = asio::ip::make_address(ip, ec);

         if (ec){
            std::cerr << "[ERROR] IP 주소 변환 실패: " << ec.message() << '\n';
            return;
        }

        tcp::endpoint server_endpoint(server_ip, 8080);
        
        acceptor_.open(tcp::v4(), ec);

        if (ec){
            std::cerr << "[ERROR] 소켓 생성 실패: "
                      << ec.message() << '\n';
            return;
        }

        std::cout << "[INFO] 연결 대기 소켓 생성 완료\n";

        acceptor_.bind(server_endpoint, ec);

        if (ec){
            std::cerr << "[ERROR] 주소 할당 실패: "
                      << ec.message() << '\n';
            return;
        }

    }

    bool start() {

        if (ec) {
            return false;
        }

        const int backlog = 5;

        // 1. listen 호출
        acceptor_.listen(backlog, ec);

        // 2. 오류 발생 시 오류 메시지 출력
        if (ec)
        {
            std::cerr << "[ERROR] listen 실패: "
                      << ec.message() << '\n';
            return false;
        }

        // 3. 오류 발생 시 false 반환

        // 4. 성공 메시지 출력
        std::cout << "[INFO] 연결 대기 상태 전환 성공\n";
        std::cout << "[INFO] Backlog 설정값 : "
                  << backlog << '\n';

        return true;
    }

    bool do_accept() {
        std::cout << "[INFO] 클라이언트 연결 대기 중" << std::endl;

        acceptor_.accept(connection_, ec);

        if (ec)
        {
            std::cerr << "[ERROR] 클라이언트 연결 수락 실패: "
                      << ec.message() << '\n';
            return false;
        }

        std::cout << "[INFO] 클라이언트 연결 성공\n";

        return true;
    }

    void relay(){

    }

    void remove_session(){

    }
};

int main () {
    asio::io_context context;

    std::cout << "[INFO] 서버 시작\n";

    std::cout << "[INFO] 연결할 서버의 ip 주소를 입력해 주세요 : ";

    std::string ip1;

    std::getline(std::cin, ip1);

    //std::cout << ip1;

    Server s1(context, ip1);
    
    if (!s1.start()) {
        return 1;
    }
    if (!s1.do_accept()) {
        return 1;
    }

    return 0;
}