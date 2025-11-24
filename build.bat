@echo off
REM Windows 사진 정리 프로그램 빌드 스크립트
REM
REM 사용 방법:
REM 1. Visual Studio 개발자 명령 프롬프트에서 실행
REM 2. 또는 일반 명령 프롬프트에서 실행 (Visual Studio 설치 필요)

echo ========================================
echo   사진 정리 프로그램 빌드
echo ========================================
echo.

REM 컴파일러 확인
where cl >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo [✓] Visual Studio 컴파일러 발견
    echo.
    echo 컴파일 중...
    cl /EHsc /std:c++17 /W4 /O2 photo_organizer.cpp /Fe:photo_organizer.exe
    goto :check_result
)

where g++ >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo [✓] MinGW 컴파일러 발견
    echo.
    echo 컴파일 중...
    g++ -std=c++17 -O2 -o photo_organizer.exe photo_organizer.cpp -lshlwapi
    goto :check_result
)

echo [✗] 오류: 컴파일러를 찾을 수 없습니다.
echo.
echo 다음 중 하나를 설치하세요:
echo   1. Visual Studio 2019 이상 (권장)
echo   2. MinGW-w64
echo.
echo Visual Studio가 설치되어 있다면:
echo   "Developer Command Prompt for VS"에서 이 스크립트를 실행하세요.
echo.
pause
exit /b 1

:check_result
if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo   빌드 성공!
    echo ========================================
    echo.
    echo 실행 파일: photo_organizer.exe
    echo.
    echo 사용 방법:
    echo   photo_organizer.exe
    echo.
) else (
    echo.
    echo ========================================
    echo   빌드 실패
    echo ========================================
    echo.
    echo 오류를 확인하고 다시 시도하세요.
    echo.
)

pause
