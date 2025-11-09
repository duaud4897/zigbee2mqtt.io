# PHP 실시간 채팅방

간단하고 사용하기 쉬운 PHP 기반 실시간 채팅 애플리케이션입니다.

## 기능

- 실시간 메시지 송수신
- 사용자별 닉네임 설정
- 자동 메시지 업데이트 (2초마다)
- 반응형 디자인 (모바일 지원)
- 로컬 스토리지를 이용한 닉네임 저장
- 깔끔하고 현대적인 UI/UX

## 파일 구조

```
chat/
├── index.html      # 메인 HTML 페이지
├── style.css       # 스타일시트
├── script.js       # 클라이언트 JavaScript
├── api.php         # 백엔드 API (메시지 저장/조회)
├── data/           # 메시지 저장 디렉토리
│   └── messages.json
└── README.md       # 이 파일
```

## 사용 방법

1. 웹 서버에 `chat` 폴더를 업로드합니다
2. `data` 폴더에 쓰기 권한이 있는지 확인합니다 (chmod 777)
3. 브라우저에서 `index.html`에 접속합니다
4. 닉네임을 입력하고 채팅을 시작합니다!

## 요구사항

- PHP 5.4 이상
- 웹 서버 (Apache, Nginx 등)
- `data` 폴더에 대한 쓰기 권한

## 주요 기능 설명

### 메시지 전송
- 텍스트 입력 후 Enter 키 또는 전송 버튼 클릭
- 최대 500자까지 입력 가능

### 닉네임 변경
- 우측 상단 사용자명을 더블클릭하여 변경 가능
- 변경된 닉네임은 로컬 스토리지에 저장됨

### 메시지 저장
- JSON 파일 형식으로 저장
- 최근 100개 메시지만 유지

## API 엔드포인트

### GET /api.php
메시지 목록 조회

**파라미터:**
- `limit` (선택): 가져올 메시지 수 (기본값: 50)

**응답:**
```json
{
  "success": true,
  "messages": [
    {
      "id": "unique_id",
      "username": "사용자명",
      "message": "메시지 내용",
      "timestamp": "2025-11-09 12:34:56",
      "timestamp_unix": 1699520096
    }
  ]
}
```

### POST /api.php
새 메시지 전송

**요청 본문:**
```json
{
  "username": "사용자명",
  "message": "메시지 내용"
}
```

**응답:**
```json
{
  "success": true,
  "message": { ... }
}
```

### DELETE /api.php
모든 메시지 삭제 (관리자용)

## 보안 고려사항

- XSS 방지: `htmlspecialchars()`를 통한 입력값 이스케이핑
- 입력 검증: 빈 값 및 최대 길이 체크
- 메시지 수 제한: 최대 100개 메시지만 저장

## 커스터마이징

### 색상 변경
`style.css`에서 그라디언트 색상을 변경할 수 있습니다:
```css
background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
```

### 업데이트 주기 변경
`script.js`에서 메시지 갱신 주기를 변경할 수 있습니다:
```javascript
refreshInterval = setInterval(loadMessages, 2000); // 2000ms = 2초
```

## 라이선스

MIT License

## 문의

문제가 발생하거나 기능 제안이 있으시면 이슈를 등록해주세요.
