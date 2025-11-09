// 전역 변수
let username = '';
let lastMessageId = null;
let refreshInterval = null;

// DOM 요소
const usernameModal = document.getElementById('usernameModal');
const usernameInput = document.getElementById('usernameInput');
const enterChatBtn = document.getElementById('enterChat');
const chatMessages = document.getElementById('chatMessages');
const messageInput = document.getElementById('messageInput');
const sendButton = document.getElementById('sendButton');
const userDisplay = document.getElementById('userDisplay');
const messageCountDisplay = document.getElementById('messageCount');

// API 엔드포인트
const API_URL = 'api.php';

// 초기화
document.addEventListener('DOMContentLoaded', function() {
    // 로컬 스토리지에서 사용자명 확인
    const savedUsername = localStorage.getItem('chatUsername');
    if (savedUsername) {
        username = savedUsername;
        initializeChat();
    } else {
        showUsernameModal();
    }
});

// 사용자명 모달 표시
function showUsernameModal() {
    usernameModal.classList.remove('hidden');
    usernameInput.focus();
}

// 사용자명 모달 숨기기
function hideUsernameModal() {
    usernameModal.classList.add('hidden');
}

// 채팅 입장
enterChatBtn.addEventListener('click', function() {
    const inputUsername = usernameInput.value.trim();
    if (inputUsername) {
        username = inputUsername;
        localStorage.setItem('chatUsername', username);
        hideUsernameModal();
        initializeChat();
    } else {
        alert('닉네임을 입력해주세요!');
    }
});

// Enter 키로 채팅 입장
usernameInput.addEventListener('keypress', function(e) {
    if (e.key === 'Enter') {
        enterChatBtn.click();
    }
});

// 채팅 초기화
function initializeChat() {
    userDisplay.textContent = `🙂 ${username}`;
    messageInput.disabled = false;
    sendButton.disabled = false;
    messageInput.focus();

    // 기존 메시지 로드
    loadMessages();

    // 2초마다 새 메시지 확인
    refreshInterval = setInterval(loadMessages, 2000);
}

// 메시지 로드
async function loadMessages() {
    try {
        const response = await fetch(API_URL);
        const data = await response.json();

        if (data.success) {
            displayMessages(data.messages);
        }
    } catch (error) {
        console.error('메시지 로드 오류:', error);
    }
}

// 메시지 표시
function displayMessages(messages) {
    // 로딩 메시지 제거
    const loadingEl = chatMessages.querySelector('.loading');
    if (loadingEl) {
        loadingEl.remove();
    }

    // 메시지 수 업데이트
    messageCountDisplay.textContent = `메시지: ${messages.length}`;

    // 새로운 메시지만 추가
    messages.forEach(msg => {
        if (!document.getElementById(`msg-${msg.id}`)) {
            addMessageToUI(msg);
        }
    });
}

// UI에 메시지 추가
function addMessageToUI(msg) {
    const messageDiv = document.createElement('div');
    messageDiv.className = msg.username === username ? 'message own' : 'message';
    messageDiv.id = `msg-${msg.id}`;

    const messageHeader = document.createElement('div');
    messageHeader.className = 'message-header';

    const usernameSpan = document.createElement('span');
    usernameSpan.className = 'message-username';
    usernameSpan.textContent = msg.username;

    const timeSpan = document.createElement('span');
    timeSpan.className = 'message-time';
    timeSpan.textContent = formatTime(msg.timestamp);

    messageHeader.appendChild(usernameSpan);
    messageHeader.appendChild(timeSpan);

    const messageContent = document.createElement('div');
    messageContent.className = 'message-content';
    messageContent.textContent = msg.message;

    messageDiv.appendChild(messageHeader);
    messageDiv.appendChild(messageContent);

    chatMessages.appendChild(messageDiv);

    // 스크롤을 맨 아래로
    chatMessages.scrollTop = chatMessages.scrollHeight;
}

// 시간 포맷팅
function formatTime(timestamp) {
    const date = new Date(timestamp);
    const hours = date.getHours().toString().padStart(2, '0');
    const minutes = date.getMinutes().toString().padStart(2, '0');
    return `${hours}:${minutes}`;
}

// 메시지 전송
async function sendMessage() {
    const message = messageInput.value.trim();

    if (!message) {
        return;
    }

    try {
        const response = await fetch(API_URL, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({
                username: username,
                message: message
            })
        });

        const data = await response.json();

        if (data.success) {
            messageInput.value = '';
            // 즉시 새 메시지 로드
            await loadMessages();
        } else {
            alert('메시지 전송 실패: ' + data.error);
        }
    } catch (error) {
        console.error('메시지 전송 오류:', error);
        alert('메시지 전송 중 오류가 발생했습니다.');
    }
}

// 전송 버튼 클릭
sendButton.addEventListener('click', sendMessage);

// Enter 키로 메시지 전송
messageInput.addEventListener('keypress', function(e) {
    if (e.key === 'Enter' && !e.shiftKey) {
        e.preventDefault();
        sendMessage();
    }
});

// 페이지 닫기 전 정리
window.addEventListener('beforeunload', function() {
    if (refreshInterval) {
        clearInterval(refreshInterval);
    }
});

// 사용자명 변경 (더블클릭)
userDisplay.addEventListener('dblclick', function() {
    const newUsername = prompt('새 닉네임을 입력하세요:', username);
    if (newUsername && newUsername.trim()) {
        username = newUsername.trim();
        localStorage.setItem('chatUsername', username);
        userDisplay.textContent = `🙂 ${username}`;
    }
});
