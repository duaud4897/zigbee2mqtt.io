# Windows 사진 정리 프로그램

년월별 폴더를 자동으로 생성하여 사진을 정리하는 C++ 프로그램입니다.

## 기능

- ✅ EXIF 데이터에서 촬영 날짜 자동 추출
- ✅ 년월별 폴더 자동 생성 (예: `2024-01`, `2024-12`)
- ✅ 사진 파일 이동 또는 복사 모드 지원
- ✅ 다양한 이미지 형식 지원 (JPG, PNG, HEIC, RAW 등)
- ✅ 중복 파일명 자동 처리
- ✅ 하위 폴더 재귀 검색
- ✅ 처리 통계 출력

## 지원 이미지 형식

- JPEG (.jpg, .jpeg)
- PNG (.png)
- GIF (.gif)
- BMP (.bmp)
- TIFF (.tiff, .tif)
- HEIC/HEIF (.heic, .heif)
- RAW (.raw, .cr2, .nef, .arw, .dng)

## 빌드 방법

### Visual Studio 사용

1. **Visual Studio 2019 이상** 설치 (C++17 지원 필요)

2. **개발자 명령 프롬프트** 열기:
   - 시작 메뉴 → Visual Studio → Developer Command Prompt

3. 소스 파일이 있는 폴더로 이동:
   ```cmd
   cd C:\path\to\source
   ```

4. 컴파일:
   ```cmd
   cl /EHsc /std:c++17 /W4 /O2 photo_organizer.cpp /Fe:photo_organizer.exe
   ```

### MinGW-w64 사용

1. **MinGW-w64** 설치
   - https://www.mingw-w64.org/ 에서 다운로드

2. 명령 프롬프트에서 컴파일:
   ```cmd
   g++ -std=c++17 -O2 -o photo_organizer.exe photo_organizer.cpp -lshlwapi
   ```

### CMake 사용 (선택사항)

`CMakeLists.txt` 파일 생성:

```cmake
cmake_minimum_required(VERSION 3.15)
project(PhotoOrganizer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(photo_organizer photo_organizer.cpp)
target_link_libraries(photo_organizer shlwapi)
```

빌드:
```cmd
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## 사용 방법

### 방법 1: 대화형 모드 (권장)

프로그램을 더블클릭하거나 명령 프롬프트에서 실행:

```cmd
photo_organizer.exe
```

프로그램이 다음을 물어봅니다:
1. 원본 폴더 경로
2. 대상 폴더 경로
3. 모드 선택 (이동/복사)

### 방법 2: 명령줄 인자

```cmd
photo_organizer.exe "C:\Pictures\Unsorted" "D:\Pictures\Organized" m
```

**인자 설명:**
- 첫 번째 인자: 원본 폴더 (정리할 사진들이 있는 폴더)
- 두 번째 인자: 대상 폴더 (정리된 사진이 저장될 폴더)
- 세 번째 인자: `m` (이동) 또는 `c` (복사)

## 사용 예시

### 예시 1: 사진 이동

```cmd
photo_organizer.exe "C:\Users\YourName\Pictures" "D:\Organized" m
```

**결과:**
```
D:\Organized\
  ├── 2023-01\
  │   ├── IMG_001.jpg
  │   └── IMG_002.jpg
  ├── 2023-12\
  │   ├── IMG_100.jpg
  │   └── IMG_101.jpg
  └── 2024-05\
      ├── IMG_200.jpg
      └── IMG_201.jpg
```

### 예시 2: 사진 복사 (원본 유지)

```cmd
photo_organizer.exe "C:\Users\YourName\Pictures" "D:\Backup" c
```

원본 사진은 그대로 유지되고, 복사본이 정리됩니다.

## 작동 원리

1. **날짜 추출 우선순위:**
   - 1순위: EXIF 데이터의 촬영 날짜
   - 2순위: 파일 생성 날짜
   - 3순위: "Unknown" 폴더에 저장

2. **폴더 구조:**
   - 형식: `YYYY-MM` (예: `2024-01`, `2024-12`)

3. **중복 처리:**
   - 같은 이름의 파일이 있으면 `filename_1.jpg`, `filename_2.jpg` 형식으로 저장

## 주의사항

⚠️ **백업 필수!**
- 이동 모드 사용 전 반드시 백업하세요
- 처음 사용시 복사 모드(`c`)로 테스트 권장

⚠️ **경로 확인:**
- 원본과 대상 경로가 정확한지 확인하세요
- 네트워크 드라이브는 느릴 수 있습니다

⚠️ **권한:**
- 관리자 권한이 필요할 수 있습니다
- 읽기 전용 파일은 처리되지 않을 수 있습니다

## 문제 해결

### 컴파일 오류

**오류: `filesystem` 을 찾을 수 없음**
- C++17 이상 사용하는지 확인
- Visual Studio 2019 이상 또는 최신 GCC/MinGW 사용

**오류: 한글이 깨짐**
- Windows 10 이상 권장
- 코드 페이지를 UTF-16으로 설정 (`_setmode` 사용)

### 실행 오류

**EXIF 데이터를 읽지 못함**
- 현재 구현은 기본적인 EXIF 파싱만 지원
- 더 정확한 날짜 추출이 필요하면 libexif 사용 권장

**일부 파일이 처리되지 않음**
- 파일 권한 확인
- 파일이 다른 프로그램에서 사용 중인지 확인

## 고급 기능 (향상 방안)

더 나은 EXIF 처리를 위해 외부 라이브러리 사용 가능:

### libexif 사용

```cpp
// libexif 설치 후
#include <libexif/exif-data.h>

// EXIF 데이터 읽기
ExifData* ed = exif_data_new_from_file(filename);
if (ed) {
    ExifEntry* entry = exif_content_get_entry(
        ed->ifd[EXIF_IFD_EXIF], EXIF_TAG_DATE_TIME_ORIGINAL
    );
    // 날짜 파싱...
    exif_data_unref(ed);
}
```

### ExifTool 사용

시스템에 ExifTool이 설치되어 있다면 호출:

```cpp
system("exiftool -DateTimeOriginal photo.jpg");
```

## 라이선스

MIT License - 자유롭게 사용, 수정, 배포 가능합니다.

## 개발자 정보

- C++17 표준 라이브러리 사용
- Windows API 활용
- 외부 라이브러리 의존성 최소화

## 버전 히스토리

- **v1.0** (2024): 초기 릴리스
  - 기본 EXIF 파싱
  - 년월별 폴더 정리
  - 이동/복사 모드

## 기여

개선 사항이나 버그 리포트는 언제든 환영합니다!
