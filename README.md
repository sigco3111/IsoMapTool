<div align="center">

# 🗺️ IsoMapTool

### MFC 기반 **다이아몬드형 아이소메트릭 타일맵 에디터**
### A Diamond-Shaped Isometric Tile Map Editor (MFC / Win32, ~2003)

<img src="Sample%20Image/ImageSet.bmp" alt="IsoMapTool — Sample Tile / Object Set" width="640" />

**2003년 VC++ 6.0 / MFC로 작성한 개인 프로젝트** — 다이아몬드형(2:1) 아이소메트릭 타일·오브젝트 기반 2D 맵 에디터.
게임 프로토타입·전략 시뮬·RPG 필드 등 **다이아몬드 격자 좌표** 위에 타일과 오브젝트를 자유롭게 배치·저장할 수 있습니다.

</div>

---

## ✨ 핵심 기능 (Features at a Glance)

| 영역 | 기능 | 설명 |
| :--- | :--- | :--- |
| 🧱 **타일 (Tile)** | BMP 시트 로드 | 외부 BMP 한 장에서 셀 분할 없이 인덱스로 참조 (`MapArr[1000][1000]`) |
| 📦 **오브젝트 (Object)** | 스프라이트 시트 + 컬러키 | 흰색(`0x00FFFFFF`) 또는 수동 지정 RGB로 투명 처리 |
| 🗺️ **다이아몬드 맵** | 2:1 비율 격자 | 기본 타일 64×32 — 화면을 굴러다니며 사선 편집 |
| 🪟 **다중 뷰 (Splitter)** | 3분할 워크스페이스 | 좌: 컨트롤 폼 / 우상: 맵 뷰 / 우하: 타일·오브젝트 팔레트 |
| 🖌️ **칠하기 (Fill)** | 시작/끝 인덱스 범위 채움 | 영역 일괄 페인트 (예: 잔디 0\~3, 물 4\~7) |
| 🧭 **가이드 / 인덱스** | 격자선 + 인덱스 표시 | 타일/맵 격자선, 각 셀의 타일 인덱스 오버레이 토글 |
| 🎯 **컬러키 모드** | 4가지 픽업 | `ColorKey / Manual / AP(투명 색상) / AR(투명 영역)` |
| 💾 **저장 / 불러오기** | CArchive 직렬화 | `Serialize()`로 타일·오브젝트·맵 한 번에 저장 |
| 📤 **맵 익스포트** | `OnExportMap` | 외부 게임 엔진용 데이터 출력 (커스텀 포맷) |
| 🧰 **상태바 / 툴바** | 표준 SDI 셸 | MFC 기본 `CFrameWnd` + `CToolBar` + `CStatusBar` |

---

## 🧩 UI 한눈에 보기 (Workspace Layout)

```
┌──────────────────────────────────────────────────────────────────────┐
│  [File] [Edit] [View] [Add Tile] [Add Obj] [Export Map]  ──────── 🛠 │ ← Toolbar (MFC)
├──────────────┬───────────────────────────────────────────────────────┤
│              │                                                       │
│  Control     │            CMapView                                   │
│  FormView    │   ┌─────┬─────┬─────┬─────┐                          │
│              │   ╱◆◆◆◆╱◆◆◆◆╱◆◆◆◆╱◆◆◆◆╲   ← 64×32 Diamond Tiles  │
│ • MapSize    │  ╱◆◆◆◆╱◆◆◆◆╱◆◆◆◆╱◆◆◆◆╱╲                           │
│ • TileSize   │ ◀◆◆◆◆◆◆◆◆◆◆◆◆◆◆◆◆◆◆◆◆◆▶  드래그 / 스크롤 / 칠하기│
│ • TileGuide  │  ╲◆◆◆◆╲◆◆◆◆╲◆◆◆◆╲◆◆◆◆╱                            │
│ • MapGuide   │   ╲◆◆◆◆╲◆◆◆◆╲◆◆◆◆╲◆◆◆◆╱                            │
│ • TileIndex  │   └─────┴─────┴─────┴─────┘                          │
│ • MapIndex   │  (다이아몬드 격자 + 인덱스 오버레이 토글)              │
│ • Fill Start │                                                       │
│ • Fill End   ├───────────────────────────────────────────────────────┤
│ • MoveCursor │  CTileView / CObjView (팔레트: 선택한 시트 미리보기)   │
│ • Colorkey   │  [ 타일 시트 ]              [ 오브젝트 시트 ]          │
│ • Manual     │  클릭 → 셀 인덱스 → 맵에 붙여넣기                      │
│ • AP / AR    │                                                       │
│ • Add Obj    │                                                       │
│ • Del Obj    │                                                       │
│ • Show Obj   │                                                       │
│ • Export Map │                                                       │
├──────────────┴───────────────────────────────────────────────────────┤
│  Status: (x, y) | Selected Tile: ## | Selected Obj: ##              │
└──────────────────────────────────────────────────────────────────────┘
```

3개의 `CSplitterWnd`로 구성:
- **`m_WndSplitter1`** — 좌(ControlView 폼) / 우(메인)
- **`m_WndSplitter2`** — 우상(MapView) / 우하(타일·오브젝트 팔레트)
- **`m_WndSplitter3`** — 우하를 가로로 다시 분할 (TileView + ObjView)

---

## 🏗️ 아키텍처 (Class Map)

```
                       ┌─────────────────────────┐
                       │      CIsoMapToolApp     │  (CWinApp)
                       └────────────┬────────────┘
                                    │ InitInstance()
                                    ▼
            ┌─────────────────────────────────────────────┐
            │                  CMainFrame                 │  (CFrameWnd)
            │  ┌──── m_wndToolBar                          │
            │  ├──── m_wndStatusBar                        │
            │  └──── m_WndSplitter1 / 2 / 3 ──┐           │
            └────────────┬─────────────────────┼───────────┘
                         │                     │
   ┌─────────────────────┼─────────────────────┼──────────────────────┐
   ▼                     ▼                     ▼                      ▼
┌──────────┐      ┌──────────────┐     ┌──────────────┐       ┌──────────────┐
│CControl  │      │   CMapView   │     │  CTileView   │       │   CObjView   │
│  View    │      │ (CScrollView)│     │(CScrollView) │       │ (CScrollView)│
│(CFormView)│     │  메인 캔버스 │     │  타일 팔레트 │       │ 오브젝트 팔레트│
└────┬─────┘      └──────┬───────┘     └──────┬───────┘       └──────┬───────┘
     │  폼 데이터         │                    │                      │
     │  동기화            │ GetDocument()      │ GetDocument()        │ GetDocument()
     └────────────────────┴────────┬───────────┴──────────────────────┘
                                  ▼
                       ┌─────────────────────────┐
                       │    CIsoMapToolDoc       │  (CDocument)
                       │  • m_MapArr[1000][1000] │  ← BYTE 타일 인덱스
                       │  • m_ObjList            │  ← CPtrList (CObjNode)
                       │  • m_ObjHeadList        │  ← CPtrList (ObjHead)
                       │  • m_Tile_BMP / m_Obj_BMP
                       │  • m_TileSizeX/Y, m_MapSizeX/Y
                       │  • Serialize(CArchive&) │
                       └────────────┬────────────┘
                                    │ (이미지 처리)
                                    ▼
                       ┌─────────────────────────┐
                       │     MemoryDC.h / DIB.h  │  ← GDI 헬퍼
                       │  • CDIB                 │  32/24/8/16 bpp 변환
                       │  • CImgDCBlank          │  빈 메모리 DC
                       │  • CImgDCFromFile       │  파일→메모리 DC
                       │  • CImgDCFromFileForMap │  격자 그리기
                       │  • CImgDCFromFileForSpr │  투명·경계 추출
                       └─────────────────────────┘
```

### 📁 파일별 책임

| 파일 | 역할 | 라인 수 |
| :--- | :--- | :---: |
| `IsoMapTool.h/.cpp` | `CIsoMapToolApp` — 앱 진입점, MFC 표준 초기화 | 49 / 154 |
| `MainFrm.h/.cpp` | `CMainFrame` — SDI 프레임, 3단 Splitter 구성 | 64 / 130 |
| `IsoMapToolDoc.h/.cpp` | `CIsoMapToolDoc` — 문서·맵 데이터·시리얼라이즈 | 116 / 664 |
| `MapView.h/.cpp` | `CMapView` — **메인 다이아몬드 캔버스** | 76 / 700+ |
| `TileView.h/.cpp` | `CTileView` — 타일 시트 팔레트 | 79 / 350+ |
| `ObjView.h/.cpp` | `CObjView` — 오브젝트 시트 팔레트 | 69 / 400+ |
| `ControlView.h/.cpp` | `CControlView` — 좌측 컨트롤 폼 | 105 / 800+ |
| `ObjNameDlg.h/.cpp` | `CObjNameDlg` — 오브젝트 이름·타입 입력 모달 | 47 / 50 |
| `ColorEdit1.h/.cpp` | `CColorEdit` — 컬러키 미리보기 `CEdit` 파생 | 55 / 60 |
| `DIB.h/.cpp` | `CDIB` — DIB 래퍼, 8/16/24/32bpp 변환 (`Convert555/565`) | 61 / 460 |
| `MemoryDC.h/.cpp` | `CImgDC*` 5종 — 메모리 DC / 파일 DC / 격자·경계 | 146 / 1,300+ |
| `resource.h` / `IsoMapTool.rc` | 다이얼로그·메뉴·아이콘·커서 정의 | 51 / 17.5KB |
| `res/cursor1.cur` | 사용자 정의 커서 | 326B |

---

## 🎮 사용 흐름 (Typical Workflow)

1. **시작** — `File → New` (또는 `ID_FILE_NEW`) → 50×50 맵, 64×32 타일 기본값
2. **타일 시트 추가** — `Add Tile` (`ID_ADD_TILE`) → `Sample Image/타일.bmp` 같은 BMP 선택
3. **오브젝트 시트 추가** — `Add Obj` (`ID_ADD_OBJ`) → `Sample Image/ImageSet.bmp` 같은 BMP 선택
4. **컬러키 설정** — 컨트롤 폼의 컬러키 박스 → `ColorKey / Manual / AP / AR` 모드 선택
5. **맵 편집** — `CMapView`에서 좌클릭 드래그로 타일 인덱스 칠하기
6. **오브젝트 배치** — `Add Obj` 체크 → `CObjView`에서 오브젝트 선택 → 맵에서 좌클릭으로 드롭
7. **이름·타입** — 더블클릭으로 `CObjNameDlg` 띄워 이름 부여
8. **저장** — `File → Save` → `CIsoMapToolDoc::Serialize()`로 한 번에 직렬화
9. **익스포트** — `Export Map` (`IDM_EXPORT_MAP`) → 외부 게임용 데이터 출력

---

## 🧪 빌드 환경 (Build / Toolchain)

> ⚠️ **이 프로젝트는 2003년 VC++ 6.0 + Visual Studio 2003(.NET) 시대를 가정합니다.**

| 항목 | 값 |
| :--- | :--- |
| **OS** | Windows 9x / 2000 / XP (Win32) |
| **IDE** | Microsoft Visual C++ 6.0 (`IsoMapTool.dsp/.dsw`) — 또는 Visual Studio 2003 (`IsoMapTool.sln/.vcproj`) |
| **Framework** | MFC (Use of MFC = 2 → MFC as Shared DLL) |
| **Character Set** | MBCS (`_MBCS`, `ks_c_5601-1987` — 코드페이지 949 / EUC-KR) |
| **빌드 구성** | `Debug|Win32` / `Release|Win32` |
| **출력** | `Debug/IsoMapTool.exe` / `Release/IsoMapTool.exe` |
| **프리컴파일 헤더** | `StdAfx.h` → `IsoMapTool.pch` |
| **서브시스템** | Windows GUI (`/SUBSYSTEM:WINDOWS`) |

### 🔨 빌드 방법 (2003년 방식 — 재현용)

```bat
:: 1) Visual C++ 6.0 설치
:: 2) File → Open Workspace → IsoMapTool.dsw
:: 3) Build → Set Active Configuration → "Win32 Debug"
:: 4) Build → Build IsoMapTool.exe (F7)
:: 5) Build → Execute IsoMapTool.exe (Ctrl+F5)
```

```bat
:: 또는 Visual Studio 2003 (7.1) — 솔루션 파일 사용
:: IsoMapTool.sln 더블클릭 → F7
```

### 🐧/🍎 비-Windows에서 빌드하기 (참고)

이 저장소는 Win32 + MFC에 강하게 결합되어 있어 **Visual Studio 없이 macOS/Linux에서 그대로 빌드할 수는 없습니다**. 다만 다음 옵션은 고려해볼 수 있습니다:

- Wine + WineG++ (헤더 의존성 문제로 권장하지 않음)
- MinGW + Win32 API (MFC가 없으므로 `CDocument`/`CFormView` 등 재작성 필요)
- **소스 학습 / 참고용**으로는 모든 헤더·리소스를 그대로 읽을 수 있습니다

> **실행 가능한 바이너리가 필요하면** Windows VM + Visual Studio 6.0이 가장 안정적입니다.

---

## 📐 좌표 시스템과 핵심 데이터 구조

### 🔷 다이아몬드형 격자 (2:1 Isometric)

```
        /\
       /  \      ┌── 타일 1개 = 64 × 32 픽셀
      /    \     │   가로:세로 = 2:1 비율
     /  ◆   \    │
     \      /    │   화면 매핑:
      \    /     │     screen.x = (mapX - mapY) * (TILE_W / 2)
       \  /      │     screen.y = (mapX + mapY) * (TILE_H / 2)
        \/       │
```

### 📦 문서 핵심 멤버

```cpp
// IsoMapToolDoc.h
#define MapArrMax_X  1000      // 맵 가로 최대 셀
#define MapArrMax_Y  1000      // 맵 세로 최대 셀
#define OBJ_MAX      255       // 오브젝트 타입 상한 (1바이트 인덱스)

struct ObjHead {               // 맵 위에 배치된 오브젝트 헤더
    int   x, y;                //   배치 좌표 (셀)
    CRect SorRt;               //   스프라이트 원본 사각형
    BYTE  Type;                //   오브젝트 타입 번호
};

struct ObjNode {               // 오브젝트 시트 한 항목
    CRect   SorRt;             //   시트 내 사각형
    CString str;               //   이름
    BYTE    Type;              //   타입
};

class CIsoMapToolDoc : public CDocument {
    BOOL  m_TileLoad, m_ObjLoad;
    CImgDCFromFileForSpr m_Tile_BMP, m_Obj_BMP;
    CString m_Tile_FileName, m_Obj_FileName;

    CPtrList m_ObjList;        // 시트 정의 (ObjNode)
    CPtrList m_ObjHeadList;    // 맵 위 배치 (ObjHead)

    int   m_TileSizeX, m_TileSizeY;   // 64 × 32 (기본)
    int   m_MapSizeX,  m_MapSizeY;    // 50 × 50 (기본)
    int   m_MapCouserX, m_MapCouserY;  // 커서 위치

    BOOL  m_TileGuideView, m_MapGuideView; // 격자선
    BOOL  m_TIndexView,    m_MIndexView;   // 인덱스 숫자
    BOOL  m_ChkAddObj,     m_ShowObj;      // 오브젝트 추가/표시
    BYTE  m_Radio_Flag;                    // 컬러키 모드

    WORD  m_SelObj;                        // 선택된 오브젝트 인덱스
    BYTE  m_R, m_G, m_B;                   // 타일 컬러키
    BYTE  m_Obj_R, m_Obj_G, m_Obj_B;       // 오브젝트 컬러키

    BYTE  m_MapArr[MapArrMax_X][MapArrMax_Y]; // 1000×1000 셀 (1MB 미만)
    BOOL  m_MLine;                            // 디버그용 격자
};
```

### 🖼️ 색상 모드 (`m_Radio_Flag`)

| 라디오 | 의미 | 처리 |
| :--- | :--- | :--- |
| `ColorKey` | 흰색 픽셀을 투명으로 | 기본값 (1픽셀 지정) |
| `Manual` | 사용자가 RGB 직접 지정 | `m_R/G/B` 사용 |
| `AP` | 시트의 Alpha/투명 픽셀 | 시트 자체의 투명 정보 사용 |
| `AR` | 투명 영역(범위) | 영역 단위 처리 |

---

## 🧠 구현 포인트 (Things Worth Studying)

### 1. `CScrollView` 파생 + 3단 Splitter
- 메인 캔버스는 `CScrollView` 기반 → 큰 맵(1000×1000)도 부드러운 스크롤
- 3개의 `CSplitterWnd`를 중첩해 Control / Map / Tile+Obj 영역을 자유롭게 비율 조정

### 2. `CImgDCBlank` / `CImgDCFromFileForSpr`
- 더블 버퍼링을 메모리 DC로 처리 → 깜빡임 없는 그리기
- `DrawTransparent()` — 컬러키 기반 스프라이트 합성
- `GetImgBoundaryFromPoint()` / `GetImgBoundaryFromRect()` — 비투명 경계 자동 산출 (오브젝트 외곽렉 자동 계산에 활용)

### 3. `CDIB` 색공간 변환
- `Convert32To16 / 24To16 / 8To16 / 16()` — 다양한 bpp BMP를 16bit (555/565)로 변환
- `Convert555(R,G,B)` / `Convert565(R,G,B)` 매크로 — 16bit 디바이스 호환
- DirectDraw 이전 시대의 **소프트웨어 표면 작업**에 자주 쓰던 패턴 학습용

### 4. `CIsoMapToolDoc::Serialize()`
- `CArchive` 기반의 MFC 표준 직렬화로 **맵 데이터 + 오브젝트 리스트 + 설정** 한 번에 저장
- `GetFirstViewPosition()` / `GetNextView()` 순회로 각 뷰에 변경 통지

### 5. `CColorEdit` (`CEdit` 서브클래싱)
- `WM_CTLCOLOR` 후킹으로 배경색을 사용자가 지정한 RGB로 칠함
- `OnCtlColor`에서 `CBrush` 반환 → 컬러키 시각 미리보기 UI

### 6. 인덱스 기반 타일맵
- `BYTE m_MapArr[1000][1000]` — 한 셀당 1바이트 = 최대 256종 타일
- 텍스처 아틀라스 없이 **인덱스만 저장**하므로 맵 파일 사이즈가 매우 작음 (1MB 미만)

---

## 🖼️ 샘플 이미지 (Sample Art)

저장소에는 테스트용 BMP가 포함돼 있습니다:

| 파일 | 크기 | 용도 |
| :--- | :---: | :--- |
| [`Sample Image/타일.bmp`](Sample%20Image/타일.bmp) | 92 KB | 타일 시트 (그라운드·잔디 등) |
| [`Sample Image/ImageSet.bmp`](Sample%20Image/ImageSet.bmp) | 786 KB | 오브젝트 시트 (캐릭터·아이템 등) |

> 2003년 작품이라 픽셀아트 시대의 자료입니다. 리소스는 외부 게임 자산이 아닌 **자체 제작 샘플**입니다.

---

## 🗂️ 백업 ZIP 히스토리 (Development Time Machine)

`BackUp/` 폴더에는 약 한 달간 진행된 **단계별 스냅샷**이 ZIP으로 보존돼 있습니다.
작업 순서는 파일 타임스탬프 기준입니다 (2003-10-19 → 2003-11-14):

| 순서 | 날짜 | ZIP | 단계 |
| :--: | :--- | :--- | :--- |
| 1 | 10-19 | `기본폼.zip` | MFC 폼 뷰 골격 — 좌측 ControlFormView 첫 등장 |
| 2 | 10-20 | `기본폼_2.zip` | 폼 보강 — 컨트롤 ID 배치·DDX/DDV |
| 3 | 10-23 | `TileView_ObjView_BMP출력.zip` | TileView/ObjView에서 BMP 그리기 성공 |
| 4 | 10-24 | `기본플로팅.zip` | Splitter 플로팅·분할 비율 조정 |
| 5 | 10-24 | `타일&맵_가이드라인.zip` | 격자선 표시 기능 추가 |
| 6 | 10-24 | `타일셀렉트.zip` | 타일 시트에서 셀 선택 |
| 7 | 10-24 | `MapView보정.zip` | MapView 사선 보정, 좌표 변환 디버깅 |
| 8 | 10-25 | `인덱스 위치 수정.zip` | 셀 인덱스 표시 위치 보정 |
| 9 | 10-27 | `MapView 이동 및 맵 수정1.zip` | MapView 스크롤 + 맵 데이터 수정 |
| 10 | 10-27 | `ColorEdit.zip` | `CColorEdit` 컨트롤 추가 |
| 11 | 10-27 | `Save&Load 처리중.zip` | Serialize 중간 단계 (저장/로드) |
| 12 | 10-28 | `OBJ_ADD&DEL.zip` | 오브젝트 추가/삭제 |
| 13 | 10-28 | `오브젝트 저장 처리.zip` | 오브젝트 직렬화 |
| 14 | 10-29 | `오브젝트 삭제 기능 추가.zip` | 오브젝트 삭제 UX 완성 |
| 15 | 10-30 | `IsoMapTool일단 완성.zip` | 🎉 **1차 완성 스냅샷** |
| 16 | 11-04 | `다이마몬드형 미처리.zip` | 정사각형 → 다이아몬드 격자 변환 시도 |
| 17 | 11-04 | `IsoMapTool일단 완성2_지그재그.zip` | 지그재그 채우기 모드 추가 |
| 18 | 11-14 | `다이아몬드 아이소메트릭 맵툴.zip` | 💎 **최종 다이아몬드 아이소메트릭 완성본** |

> 진행 강도: **약 4주에 걸쳐 18개 스냅샷**. 1차 완성(10-30) → 격자 변형(11-04) → 최종본(11-14) 순서로 진화.

---

## 📁 디렉토리 구조 (Final Tree)

```
IsoMapTool/
├── 📄 README.md                       ← (이 파일)
├── 📄 ReadMe.txt                      ← MFC AppWizard 원본
│
├── 🏗️ 프로젝트 파일 (IDE)
│   ├── IsoMapTool.dsp / .dsw          ← VC++ 6.0
│   ├── IsoMapTool.sln / .vcproj       ← Visual Studio 2003 (.NET)
│   ├── IsoMapTool.opt / .ncb / .clw   ← 워크스페이스 캐시
│   ├── IsoMapTool.aps                 ← 리소스 심볼
│   └── IsoMapTool.positions           ← 에디터 창 위치
│
├── 💻 소스 (Application)
│   ├── IsoMapTool.h / .cpp            ← CWinApp
│   ├── MainFrm.h / .cpp               ← CFrameWnd + 3단 Splitter
│   ├── IsoMapToolDoc.h / .cpp         ← CDocument
│   ├── IsoMapToolView.h / .cpp        ← 기본 CView
│   ├── MapView.h / .cpp               ← 메인 캔버스
│   ├── TileView.h / .cpp              ← 타일 팔레트
│   ├── ObjView.h / .cpp               ← 오브젝트 팔레트
│   ├── ControlView.h / .cpp           ← 좌측 폼
│   ├── ObjNameDlg.h / .cpp            ← 이름/타입 입력
│   ├── ColorEdit1.h / .cpp            ← 컬러키 CEdit
│   ├── StdAfx.h / .cpp                ← PCH
│   ├── resource.h                     ← 리소스 ID
│   ├── IsoMapTool.rc                  ← 리소스 스크립트
│   ├── DIB.h / .cpp                   ← DIB 유틸
│   └── MemoryDC.h / .cpp              ← 메모리 DC 유틸
│
├── 🖼️ 리소스 (res/)
│   ├── IsoMapTool.ico                 ← 앱 아이콘
│   ├── IsoMapToolDoc.ico              ← 문서 아이콘
│   ├── Toolbar.bmp                    ← 툴바 비트맵
│   ├── cursor1.cur                    ← 사용자 커서
│   └── IsoMapTool.rc2                 ← 추가 리소스
│
├── 🖼️ 샘플 (Sample Image/)
│   ├── 타일.bmp                       ← 타일 시트 샘플
│   └── ImageSet.bmp                   ← 오브젝트 시트 샘플
│
├── 💾 백업 스냅샷 (BackUp/)  ← 18개 ZIP, 위 히스토리 표 참고
│
├── 🔨 빌드 산출물 (Debug/ Release/)
│   ├── IsoMapTool.exe                 ← Debug 빌드 산출물
│   ├── IsoMapTool.pdb / .pch          ← 디버그 심볼
│   ├── *.obj / *.sbr / *.bsc          ← 컴파일 중간 산출물
│   ├── vc60.idb / vc60.pdb            ← VC6 심볼
│   ├── vc70.idb / vc70.pdb            ← VC7 심볼
│   └── BuildLog.htm                   ← 빌드 로그
│
└── (시스템) .DS_Store                  ← macOS 메타데이터
```

---

## 🧰 알려진 한계 / Legacy Notes

- **VC++ 6.0 / MBCS 종속** — 2026년 현재 그대로 빌드하려면 Visual Studio 6.0 또는 2003이 사실상 필요합니다.
- **MBCS + 코드페이지 949** — 모든 문자열이 EUC-KR로 작성. UTF-8 변환 시 `W` 접미 API(예: `CStringW`)로 마이그레이션 필요.
- **`Debug/` 폴더 잔재** — `*.pdb`, `*.obj`, `*.sbr` 등 빌드 산출물이 포함되어 있습니다. GitHub에 그대로 푸시할 때는 `.gitignore`에 등록하는 것을 권장합니다.
- **`BackUp/` 폴더** — 단계별 ZIP 스냅샷은 **학습·역사 보존용**입니다. 의도적으로 보존했습니다.
- **`IsoMapTool.opt / .ncb / .suo`** — VC++ 6.0 / 2003 워크스페이스 캐시. 사용자별 환경에 의존하므로 공유 저장소에서는 보통 무시합니다.
- **DirectDraw / OpenGL 미사용** — 순수 GDI + 메모리 DC 기반. 2003년대에 흔한 **소프트웨어 렌더링 타일맵 에디터** 패턴입니다.

---

## 🛠️ 개선 아이디어 (If You Want to Modernize)

- [ ] MBCS → Unicode (UTF-8/UTF-16) 마이그레이션, `CStringW` 적용
- [ ] MFC `CFormView` → Qt / wxWidgets / .NET WinForms / WPF 포팅
- [ ] GDI 메모리 DC → GDI+ / Direct2D / Skia / SDL2 / WebGL 렌더링 백엔드 교체
- [ ] `m_MapArr[1000][1000]` 1바이트 제한 → 가변 비트 깊이 (월드 좌표 무한 스크롤)
- [ ] 직렬화 포맷 → JSON / MessagePack / Protobuf
- [ ] 익스포터 → Tiled `.tmx` / LDtk / Godot 타일맵 호환
- [ ] macOS/Linux 빌드 (SDL2 + ImGui 포팅) — 코드 정리 필요

---

## 📜 라이선스 / Attribution

이 소스는 **개인 학습·아카이빙 목적**으로 백업된 자료입니다.
- 2003년 작성 시점의 한국어 코드 주석(`//Ÿ�� �ε���` 등)은 **EUC-KR 인코딩**을 그대로 보존했습니다.
- `Sample Image/`의 BMP는 **테스트용 자체 제작 자료**입니다.
- 외부 SDK, 엔진, 게임 자산은 포함되어 있지 않습니다.
- 상업적 사용보다는 **MFC·GDI·타일맵 학습 참고용**으로 보시길 권장합니다.

> 💡 2003년 개인 프로젝트지만, **다이아몬드형 아이소메트릭 좌표**, **인덱스 기반 타일맵**, **메모리 DC 더블 버퍼링**, **MFC Splitter 다중 뷰**, **CArchive 직렬화** 같은 패턴은 지금도 2D 게임 에디터·전략 시뮬 개발의 좋은 참고가 됩니다.

---

<div align="center">

**[ ⭐ History: 2003.10.19 → 2003.11.14 — 18 스냅샷, 4주 ]**

Made with 💾 in 2003 — preserved in 2026

</div>
