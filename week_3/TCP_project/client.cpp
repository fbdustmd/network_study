#include <iostream>
#include <boost/asio.hpp>

namespace asio = boost::asio;
using tcp = asio::ip::tcp;

int main()
{
    // Boost.Asio 입출력 실행 환경 생성
    asio::io_context context;

    boost::system::error_code ec;
    int exit_code = 0;

    std::cout << "[INFO] 클라이언트 시작\n";

    // --------------------------------------------------
    // 1. 접속할 서버의 IP 주소 및 포트 설정
    // --------------------------------------------------

    asio::ip::address server_ip =
        asio::ip::make_address("127.0.0.1", ec);

    if (ec)
    {
        std::cerr << "[ERROR] IP 주소 변환 실패: "
                  << ec.message() << '\n';
        return 1;
    }

    tcp::endpoint server_endpoint(server_ip, 8080);

    // --------------------------------------------------
    // 2. 클라이언트 소켓 생성
    // --------------------------------------------------

    tcp::socket client_socket(context);

    client_socket.open(tcp::v4(), ec);

    if (ec)
    {
        std::cerr << "[ERROR] 소켓 생성 실패: "
                  << ec.message() << '\n';
        return 1;
    }

    std::cout << "[INFO] 클라이언트 소켓 생성 완료\n";

    // --------------------------------------------------
    // 3. 서버 연결 요청
    // --------------------------------------------------

    std::cout << "[INFO] 서버 연결 시도 중"
              << std::endl;

    client_socket.connect(server_endpoint, ec);

    if (ec)
    {
        std::cerr << "[ERROR] 서버 연결 실패: "
                  << ec.message() << '\n';
        return 1;
    }

    std::cout << "[INFO] 서버 연결 성공\n";

    // --------------------------------------------------
    // 4. 연결된 서버의 IP 주소 및 포트 조회
    // --------------------------------------------------

    tcp::endpoint remote_endpoint =
        client_socket.remote_endpoint(ec);

    if (ec)
    {
        std::cerr << "[ERROR] 서버 주소 조회 실패: "
                  << ec.message() << '\n';
        return 1;
    }

    std::cout << "[INFO] 서버 IP : "
              << remote_endpoint.address() << '\n';

    std::cout << "[INFO] 서버 Port : "
              << remote_endpoint.port() << '\n';

    // --------------------------------------------------
    // 5. 클라이언트 송신 방향 종료
    // --------------------------------------------------

    boost::system::error_code shutdown_ec;

    client_socket.shutdown(
        tcp::socket::shutdown_send,
        shutdown_ec
    );

    if (shutdown_ec)
    {
        std::cerr << "[ERROR] 클라이언트 송신 종료 요청 실패: "
                  << shutdown_ec.message() << '\n';

        exit_code = 1;
    }
    else
    {
        std::cout << "[INFO] 클라이언트 송신 종료 요청 성공\n";
    }

    // --------------------------------------------------
    // 6. 데이터 수신 및 서버 송신 종료 감지
    // --------------------------------------------------

    char receive_buffer[32]{};

    boost::system::error_code read_ec;

    while (!shutdown_ec)
    {
        std::size_t bytes_received =
            client_socket.read_some(
                asio::buffer(receive_buffer),
                read_ec
            );

        // 정상적인 데이터 수신
        if (!read_ec)
        {
            std::cout << "[INFO] 받은 바이트 수 : "
                      << bytes_received << '\n';

            continue;
        }

        // 서버의 정상적인 송신 종료
        if (read_ec == asio::error::eof)
        {
            std::cout << "[INFO] 서버 송신 종료 감지\n";
        }
        // 연결 재설정 감지
        else if (read_ec == asio::error::connection_reset)
        {
            std::cerr << "[ERROR] 서버 연결 재설정 감지\n";

            exit_code = 1;
        }
        // 기타 수신 오류
        else
        {
            std::cerr << "[ERROR] 데이터 수신 실패: "
                      << read_ec.message() << '\n';

            exit_code = 1;
        }

        break;
    }

    // --------------------------------------------------
    // 7. 클라이언트 소켓 정리
    // --------------------------------------------------

    boost::system::error_code close_ec;

    client_socket.close(close_ec);

    if (close_ec)
    {
        std::cerr << "[ERROR] 클라이언트 소켓 닫기 실패: "
                  << close_ec.message() << '\n';

        exit_code = 1;
    }
    else
    {
        std::cout << "[INFO] 클라이언트 소켓 닫기 완료\n";
    }

    std::cout << "[INFO] 클라이언트 종료\n";

    return exit_code;
}