<?php
header('Content-Type: application/json');
header('Access-Control-Allow-Origin: *');

// 메시지 저장 파일 경로
$messagesFile = __DIR__ . '/data/messages.json';

// 파일이 없으면 생성
if (!file_exists($messagesFile)) {
    file_put_contents($messagesFile, json_encode([]));
}

// 요청 메소드에 따라 처리
$method = $_SERVER['REQUEST_METHOD'];

switch ($method) {
    case 'GET':
        // 메시지 조회
        $messages = json_decode(file_get_contents($messagesFile), true);

        // 최근 메시지부터 가져오기 (옵션)
        $limit = isset($_GET['limit']) ? intval($_GET['limit']) : 50;
        $messages = array_slice($messages, -$limit);

        echo json_encode([
            'success' => true,
            'messages' => $messages
        ]);
        break;

    case 'POST':
        // 메시지 저장
        $input = json_decode(file_get_contents('php://input'), true);

        if (!isset($input['username']) || !isset($input['message'])) {
            http_response_code(400);
            echo json_encode([
                'success' => false,
                'error' => '사용자명과 메시지가 필요합니다.'
            ]);
            exit;
        }

        // 입력값 검증 및 정리
        $username = htmlspecialchars(trim($input['username']));
        $message = htmlspecialchars(trim($input['message']));

        if (empty($username) || empty($message)) {
            http_response_code(400);
            echo json_encode([
                'success' => false,
                'error' => '사용자명과 메시지는 비어있을 수 없습니다.'
            ]);
            exit;
        }

        // 기존 메시지 로드
        $messages = json_decode(file_get_contents($messagesFile), true);

        // 새 메시지 추가
        $newMessage = [
            'id' => uniqid(),
            'username' => $username,
            'message' => $message,
            'timestamp' => date('Y-m-d H:i:s'),
            'timestamp_unix' => time()
        ];

        $messages[] = $newMessage;

        // 최근 100개 메시지만 유지
        if (count($messages) > 100) {
            $messages = array_slice($messages, -100);
        }

        // 파일에 저장
        file_put_contents($messagesFile, json_encode($messages, JSON_PRETTY_PRINT | JSON_UNESCAPED_UNICODE));

        echo json_encode([
            'success' => true,
            'message' => $newMessage
        ]);
        break;

    case 'DELETE':
        // 모든 메시지 삭제 (관리자 기능)
        file_put_contents($messagesFile, json_encode([]));
        echo json_encode([
            'success' => true,
            'message' => '모든 메시지가 삭제되었습니다.'
        ]);
        break;

    default:
        http_response_code(405);
        echo json_encode([
            'success' => false,
            'error' => '지원하지 않는 메소드입니다.'
        ]);
        break;
}
?>
