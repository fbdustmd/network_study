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

    std::cout << "[INFO] 서버 시작\n";

    // --------------------------------------------------
    // 1. 서버 IP 주소 및 포트 설정
    // --------------------------------------------------

    asio::ip::address server_ip = asio::ip::make_address("127.0.0.1", ec);
    // ip 주소를 네트워크 통신에 사용할수 있는 2진수로 반환해줌 

    if (ec)
    {
        std::cerr << "[ERROR] IP 주소 변환 실패: " << ec.message() << '\n';
        return 1;
    } // ip 주소 변환 실패시 

    tcp::endpoint server_endpoint(server_ip, 8080);
    // 서버 소켓의 엔드포인트 객체를 만들고 거기에 ip 주소 및 포트를 넣어줌 

    // --------------------------------------------------
    // 2. 연결 대기 소켓 생성
    // --------------------------------------------------

    tcp::acceptor acceptor(context);
    // acceptor 은 소켓이 연결이 되기 전 대기하는 공간같은 개념임 
    // tcp 연결 요청을 기다리고 수락하는 리스닝 소켓을 관리하는 객체임 
    // 여기서 backlog 은 여기서 관리할 소켓의 개수 즉 대기열임 

    acceptor.open(tcp::v4(), ec);
    // 여기서 리스닝 소켓을 오픈하면서 () 안에 첫번째 칸에는 사용할 프로토콜을 지정해줌 
    // vs code 에서 직접적으로 여는건 아니고 운영체제에 이 프로토콜을 사용하는 소켓을 열어주세요
    // 라고 요청을 하는 느낌임. 걍 생성하는거라 기억해도 괜찮음 

    if (ec)
    {
        std::cerr << "[ERROR] 소켓 생성 실패: "
                  << ec.message() << '\n';
        return 1;
    } // 별거이님 실패시 그냥 오류메세지 뜨게끔 해주는 조건문 

    std::cout << "[INFO] 연결 대기 소켓 생성 완료\n";

    // --------------------------------------------------
    // 3. 서버 IP 주소 및 포트 할당
    // --------------------------------------------------

    acceptor.bind(server_endpoint, ec);
    // 리스닝 소켓에 주소를 연결해주는 함수 즉 리스닝 소켓에 ip주소 및 포트를 입력한거임 

    if (ec)
    {
        std::cerr << "[ERROR] 주소 할당 실패: "
                  << ec.message() << '\n';
        return 1;
    }

    tcp::endpoint local_endpoint = acceptor.local_endpoint(ec);
    // 현제 리스닝 소켓에 ep 가 잘 연결되었는지 확인해주는 함수 솔직히 필요없음

    if (ec)
    {
        std::cerr << "[ERROR] 지역 주소 조회 실패: "
                  << ec.message() << '\n';
        return 1;
    }

    std::cout << "[INFO] 서버 IP : "
              << local_endpoint.address() << '\n';

    std::cout << "[INFO] 서버 Port : "
              << local_endpoint.port() << '\n';

    // --------------------------------------------------
    // 4. 연결 요청 대기 상태 전환
    // --------------------------------------------------

    const int backlog = 5;

    acceptor.listen(backlog, ec);
    // 소켓을 TCP 연결 요청을 받을 수 있는 리스닝 상태로 전환함
    // backlog는 아직 accept()로 수락하지 않은 연결의 대기열 크기를 지정함
    // 실제 대기열 한도와 동작 방식은 운영체제에 따라 다를 수 있음
    // 이미 accept()로 수락한 연결 소켓의 수는 backlog와 별개임
    if (ec)
    {
        std::cerr << "[ERROR] listen 실패: "
                  << ec.message() << '\n';
        return 1;
    }

    std::cout << "[INFO] 연결 대기 상태 전환 성공\n";
    std::cout << "[INFO] Backlog 설정값 : "
              << backlog << '\n';

    // --------------------------------------------------
    // 5. 클라이언트 연결 수락
    // --------------------------------------------------

    tcp::socket connection(context);
    // 실제 송수신을 할 tcp 소켓을 관리하는 객체를 생성하는 코드임 
    // 즉 backlog 에서 대기중인 소켓들이 자기 순서가 올시 여기 소켓으로 넘어오는거임 

    std::cout << "[INFO] 클라이언트 연결 대기 중" << std::endl;
    // client 가 연결하기를 기다리는 단계 

    acceptor.accept(connection, ec);
    // 소켓을 리스닝 상태로 전환후 운영체제에서 클아이언트에서 3way handshake
    // 요청을 받고 대기 상태일때 accept 명령어를 실행시 거기에 할당된 관리 소켓에 
    // 소켓을 넘겨주는 느낌임 

    if (ec)
    {
        std::cerr << "[ERROR] 클라이언트 연결 수락 실패: "
                  << ec.message() << '\n';
        return 1;
    }

    std::cout << "[INFO] 클라이언트 연결 성공\n";

    // --------------------------------------------------
    // 6. 클라이언트 IP 주소 및 포트 조회
    // --------------------------------------------------

    tcp::endpoint remote_endpoint = connection.remote_endpoint(ec);
    // 연결된 소켓의 ep 를 조회하는 주소임 

    if (ec)
    {
        std::cerr << "[ERROR] 클라이언트 주소 조회 실패: "
                  << ec.message() << '\n';
        return 1;
    }

    std::cout << "[INFO] 클라이언트 IP : "
              << remote_endpoint.address() << '\n';

    std::cout << "[INFO] 클라이언트 Port : "
              << remote_endpoint.port() << '\n';

    // --------------------------------------------------
    // 7. 데이터 수신 및 클라이언트 송신 종료 감지
    // --------------------------------------------------

    char receive_buffer[16]{};

    boost::system::error_code read_ec;

    while (true)
    {
        std::size_t bytes_received = 
            connection.read_some(asio::buffer(receive_buffer),read_ec);
        // 클라이언트에서 수신한 데이터를 receive_buffer 배열에 저장을 하고 실제로 읽어드린
        // 바이트 수를 반환하는 코드임. 

        // 정상적인 데이터 수신
        if (!read_ec)
        {
            std::cout << "[INFO] 받은 바이트 수 : "
                      << bytes_received << '\n';

            continue;
            // continue 가 헷갈려서 남김 
            // continue 는 만약 이 조건을 만족할시 뒤에 나오는 명령어를 뛰어넘기고 반복문을 
            // 다시 실행하는 명령어임, 실제로는 나도 처음써봄 신기신기 
        }

        // 클라이언트의 정상적인 송신 종료
        // *송신 : 데이터를 보냄 
        if (read_ec == asio::error::eof)
        {
            // ec 의 작동방식을 잘 알아야함, 문제가 생길때만 ec에 값을 저장하는게 아니라 상태 
            // 자체를 저장함 정상 수신이 0 다른오류 생길시 다른값 넣고 이런식으로 근데 만약 
            // client 가 송신종료 요청을 보낼시 eof 값이 ec 에 저장되는것임 
            std::cout << "[INFO] 클라이언트 송신 종료 감지\n";

            // 서버의 송신 방향 종료
            boost::system::error_code shutdown_ec;

            connection.shutdown(
                tcp::socket::shutdown_send,
                shutdown_ec
            );

            if (shutdown_ec) // ec는 정상적으로 작동할시 0을 반환 
            {
                std::cerr << "[ERROR] 서버 송신 종료 요청 실패: "
                          << shutdown_ec.message() << '\n';

                exit_code = 1;
            }
            else
            {
                std::cout << "[INFO] 서버 송신 종료 요청 성공\n";
            }
        }
        // 연결 재설정 감지
        else if (read_ec == asio::error::connection_reset)
        {
            std::cerr << "[ERROR] 클라이언트 연결 재설정 감지\n";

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
    // 8. 연결된 소켓 정리
    // --------------------------------------------------

    boost::system::error_code close_ec;

    connection.close(close_ec);
    // 소켓 닫는거 

    if (close_ec)
    {
        std::cerr << "[ERROR] 연결 소켓 닫기 실패: "
                  << close_ec.message() << '\n';

        exit_code = 1;
    }
    else
    {
        std::cout << "[INFO] 연결 소켓 닫기 완료\n";
    }

    // --------------------------------------------------
    // 9. 연결 대기 소켓 정리
    // --------------------------------------------------

    acceptor.close(close_ec);
    // 대기하는 소켓도 닫는거 

    if (close_ec)
    {
        std::cerr << "[ERROR] 연결 대기 소켓 닫기 실패: "
                  << close_ec.message() << '\n';

        exit_code = 1;
    }
    else
    {
        std::cout << "[INFO] 연결 대기 소켓 닫기 완료\n";
    }

    std::cout << "[INFO] 서버 종료\n";

    return exit_code;
}