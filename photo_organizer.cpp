/*
 * Photo Organizer for Windows
 * 사진을 년월별 폴더로 자동 정리하는 프로그램
 *
 * 기능:
 * - EXIF 데이터에서 촬영 날짜 추출
 * - 년월별 폴더 자동 생성 (예: 2024-01, 2024-02)
 * - 사진 파일을 해당 폴더로 이동 또는 복사
 */

#include <windows.h>
#include <shlwapi.h>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <sstream>

#pragma comment(lib, "shlwapi.lib")

namespace fs = std::filesystem;

class PhotoOrganizer {
private:
    std::wstring sourcePath;
    std::wstring destPath;
    bool copyMode; // true: 복사, false: 이동
    std::map<std::wstring, int> stats; // 통계 정보

    // 지원하는 이미지 확장자
    const std::vector<std::wstring> imageExtensions = {
        L".jpg", L".jpeg", L".png", L".gif", L".bmp",
        L".tiff", L".tif", L".heic", L".heif", L".raw",
        L".cr2", L".nef", L".arw", L".dng"
    };

    // EXIF 날짜 형식: "YYYY:MM:DD HH:MM:SS"
    struct ExifDateTime {
        int year = 0;
        int month = 0;
        int day = 0;
        bool valid = false;
    };

    // 이미지 파일 확장자 확인
    bool isImageFile(const std::wstring& filename) {
        std::wstring ext = fs::path(filename).extension().wstring();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::towlower);

        return std::find(imageExtensions.begin(), imageExtensions.end(), ext) != imageExtensions.end();
    }

    // 파일 생성/수정 날짜로부터 년월 추출
    std::wstring getYearMonthFromFileTime(const std::wstring& filepath) {
        WIN32_FILE_ATTRIBUTE_DATA fileInfo;
        if (!GetFileAttributesExW(filepath.c_str(), GetFileExInfoStandard, &fileInfo)) {
            return L"";
        }

        SYSTEMTIME st;
        FileTimeToSystemTime(&fileInfo.ftCreationTime, &st);

        std::wstringstream ss;
        ss << st.wYear << L"-" << std::setfill(L'0') << std::setw(2) << st.wMonth;
        return ss.str();
    }

    // 간단한 EXIF 파싱 (JPEG 파일용)
    ExifDateTime parseExifDate(const std::wstring& filepath) {
        ExifDateTime result;

        std::ifstream file(filepath, std::ios::binary);
        if (!file.is_open()) {
            return result;
        }

        // JPEG 마커 확인
        unsigned char marker[2];
        file.read(reinterpret_cast<char*>(marker), 2);
        if (marker[0] != 0xFF || marker[1] != 0xD8) {
            return result; // JPEG 파일이 아님
        }

        // EXIF 데이터 찾기 (간단한 구현)
        // 실제로는 libexif 같은 라이브러리를 사용하는 것이 좋습니다
        std::vector<char> buffer(65536);
        file.read(buffer.data(), buffer.size());

        std::string data(buffer.begin(), buffer.end());

        // "DateTime" EXIF 태그 찾기
        size_t pos = data.find("DateTime");
        if (pos != std::string::npos) {
            // 날짜 형식 찾기: YYYY:MM:DD
            for (size_t i = pos; i < std::min(pos + 100, data.size() - 19); ++i) {
                if (isdigit(data[i]) && data[i+4] == ':' && data[i+7] == ':') {
                    std::string dateStr = data.substr(i, 10);
                    try {
                        result.year = std::stoi(dateStr.substr(0, 4));
                        result.month = std::stoi(dateStr.substr(5, 2));
                        result.day = std::stoi(dateStr.substr(8, 2));

                        if (result.year >= 1900 && result.year <= 2100 &&
                            result.month >= 1 && result.month <= 12 &&
                            result.day >= 1 && result.day <= 31) {
                            result.valid = true;
                            return result;
                        }
                    } catch (...) {
                        // 파싱 실패
                    }
                }
            }
        }

        return result;
    }

    // 파일로부터 년월 정보 추출
    std::wstring extractYearMonth(const std::wstring& filepath) {
        // 1. EXIF 데이터에서 추출 시도
        ExifDateTime exifDate = parseExifDate(filepath);
        if (exifDate.valid) {
            std::wstringstream ss;
            ss << exifDate.year << L"-" << std::setfill(L'0') << std::setw(2) << exifDate.month;
            return ss.str();
        }

        // 2. 파일 생성 날짜 사용
        std::wstring yearMonth = getYearMonthFromFileTime(filepath);
        if (!yearMonth.empty()) {
            return yearMonth;
        }

        // 3. 알 수 없는 경우
        return L"Unknown";
    }

    // 폴더 생성
    bool createDirectory(const std::wstring& path) {
        try {
            if (!fs::exists(path)) {
                fs::create_directories(path);
                return true;
            }
            return true;
        } catch (const std::exception& e) {
            std::wcerr << L"폴더 생성 실패: " << path << std::endl;
            return false;
        }
    }

    // 파일 이동 또는 복사
    bool moveOrCopyFile(const std::wstring& source, const std::wstring& dest) {
        try {
            // 대상 파일이 이미 존재하는지 확인
            if (fs::exists(dest)) {
                // 파일명에 번호 추가
                std::wstring destDir = fs::path(dest).parent_path().wstring();
                std::wstring filename = fs::path(dest).stem().wstring();
                std::wstring ext = fs::path(dest).extension().wstring();

                int counter = 1;
                std::wstring newDest;
                do {
                    newDest = destDir + L"\\" + filename + L"_" + std::to_wstring(counter) + ext;
                    counter++;
                } while (fs::exists(newDest));

                dest = newDest;
            }

            if (copyMode) {
                fs::copy_file(source, dest, fs::copy_options::overwrite_existing);
            } else {
                fs::rename(source, dest);
            }
            return true;
        } catch (const std::exception& e) {
            std::wcerr << L"파일 처리 실패: " << source << std::endl;
            return false;
        }
    }

public:
    PhotoOrganizer(const std::wstring& src, const std::wstring& dest, bool copy = false)
        : sourcePath(src), destPath(dest), copyMode(copy) {
    }

    // 사진 정리 실행
    void organize() {
        std::wcout << L"========================================" << std::endl;
        std::wcout << L"  사진 정리 프로그램" << std::endl;
        std::wcout << L"========================================" << std::endl;
        std::wcout << L"원본 경로: " << sourcePath << std::endl;
        std::wcout << L"대상 경로: " << destPath << std::endl;
        std::wcout << L"모드: " << (copyMode ? L"복사" : L"이동") << std::endl;
        std::wcout << L"========================================\n" << std::endl;

        if (!fs::exists(sourcePath)) {
            std::wcerr << L"오류: 원본 경로가 존재하지 않습니다." << std::endl;
            return;
        }

        // 대상 폴더 생성
        createDirectory(destPath);

        int processedCount = 0;
        int errorCount = 0;

        // 모든 이미지 파일 처리
        try {
            for (const auto& entry : fs::recursive_directory_iterator(sourcePath)) {
                if (!entry.is_regular_file()) {
                    continue;
                }

                std::wstring filepath = entry.path().wstring();

                if (!isImageFile(filepath)) {
                    continue;
                }

                // 년월 추출
                std::wstring yearMonth = extractYearMonth(filepath);

                // 대상 폴더 생성
                std::wstring destFolder = destPath + L"\\" + yearMonth;
                if (!createDirectory(destFolder)) {
                    errorCount++;
                    continue;
                }

                // 파일명 생성
                std::wstring filename = entry.path().filename().wstring();
                std::wstring destFile = destFolder + L"\\" + filename;

                // 파일 이동/복사
                std::wcout << L"처리 중: " << filename << L" -> " << yearMonth << L"\\" << std::endl;

                if (moveOrCopyFile(filepath, destFile)) {
                    processedCount++;
                    stats[yearMonth]++;
                } else {
                    errorCount++;
                }
            }
        } catch (const std::exception& e) {
            std::wcerr << L"오류 발생: " << e.what() << std::endl;
        }

        // 통계 출력
        std::wcout << L"\n========================================" << std::endl;
        std::wcout << L"  처리 완료" << std::endl;
        std::wcout << L"========================================" << std::endl;
        std::wcout << L"총 처리된 파일: " << processedCount << std::endl;
        std::wcout << L"오류 발생: " << errorCount << std::endl;
        std::wcout << L"\n폴더별 통계:" << std::endl;

        for (const auto& [folder, count] : stats) {
            std::wcout << L"  " << folder << L": " << count << L"개" << std::endl;
        }
        std::wcout << L"========================================" << std::endl;
    }
};

// 메인 함수
int wmain(int argc, wchar_t* argv[]) {
    // 한글 출력 설정
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);

    std::wcout << L"\n";
    std::wcout << L"╔═══════════════════════════════════════╗\n";
    std::wcout << L"║    Windows 사진 정리 프로그램         ║\n";
    std::wcout << L"╚═══════════════════════════════════════╝\n";
    std::wcout << L"\n";

    std::wstring sourcePath, destPath;
    wchar_t mode;

    // 명령줄 인자 처리
    if (argc >= 3) {
        sourcePath = argv[1];
        destPath = argv[2];
        mode = (argc >= 4 && argv[3][0] == L'c') ? L'c' : L'm';
    } else {
        // 대화형 모드
        std::wcout << L"원본 폴더 경로를 입력하세요: ";
        std::getline(std::wcin, sourcePath);

        std::wcout << L"대상 폴더 경로를 입력하세요: ";
        std::getline(std::wcin, destPath);

        std::wcout << L"모드를 선택하세요 (m=이동, c=복사) [m]: ";
        std::wcin >> mode;
        if (mode != L'c' && mode != L'C') {
            mode = L'm';
        }
    }

    // 경로에서 따옴표 제거
    sourcePath.erase(std::remove(sourcePath.begin(), sourcePath.end(), L'\"'), sourcePath.end());
    destPath.erase(std::remove(destPath.begin(), destPath.end(), L'\"'), destPath.end());

    bool copyMode = (mode == L'c' || mode == L'C');

    // 확인
    std::wcout << L"\n설정 확인:" << std::endl;
    std::wcout << L"  원본: " << sourcePath << std::endl;
    std::wcout << L"  대상: " << destPath << std::endl;
    std::wcout << L"  모드: " << (copyMode ? L"복사" : L"이동") << std::endl;
    std::wcout << L"\n계속하시겠습니까? (y/n): ";

    wchar_t confirm;
    std::wcin >> confirm;

    if (confirm != L'y' && confirm != L'Y') {
        std::wcout << L"취소되었습니다." << std::endl;
        return 0;
    }

    // 사진 정리 실행
    PhotoOrganizer organizer(sourcePath, destPath, copyMode);
    organizer.organize();

    std::wcout << L"\n아무 키나 누르면 종료합니다...";
    std::wcin.ignore();
    std::wcin.get();

    return 0;
}
