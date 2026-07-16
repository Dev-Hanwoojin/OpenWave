# Openwave

[JUCE](https://juce.com)로 만든 Serum 스타일 웨이브테이블 신디사이저 플러그인(VST3 / AU / Standalone)입니다.

[**English**](README.md) | 한국어

![Openwave screenshot](docs/screenshot.png)

## 다운로드

**[⬇ Windows 설치파일 최신 버전 받기](https://github.com/Dev-Hanwoojin/OpenWave/releases/latest)**

VST3 플러그인과 Standalone 앱을 설치합니다 — DAW나 개발 도구가 없어도 됩니다. 설치파일은 서명되어 있지 않아서 처음 실행할 때 Windows SmartScreen 경고가 뜰 수 있는데, "추가 정보" > "실행"을 누르면 됩니다.

## 지원 운영체제

| OS | 상태 |
| --- | --- |
| Windows 10/11 (x64) | 테스트 완료 — 위 설치파일 제공 (VST3 + Standalone) |
| macOS | 미검증 — CMake에 `AU`/`VST3`/`Standalone` 타겟이 선언되어 있어 빌드는 될 것으로 예상되지만, 아직 배포용 설치파일은 없음. 소스에서 직접 빌드 필요 |
| Linux | 지원하지 않음 |

## 기능

- Basic Shapes / Custom / Wavetable 모드를 지원하는 듀얼 오실레이터, WT Pos로 프레임을 단계별로 선택하는 방식의 웨이브테이블, 유니즌
- Poly / Mono / Legato 모드와 글라이드(포르타멘토)를 지원하는 16보이스 폴리포니
- 템포 싱크가 가능한 LFO 2개, 자유롭게 그릴 수 있는 커스텀 파형, 드래그 앤 드롭 모듈레이션 매트릭스
- 구간별로 커브를 그릴 수 있는 ADSR 엔벨로프
- 글로벌 필터, 디스토션, 리버브
- 사운드를 `.owpreset` 파일로 저장하고 불러오는 프리셋 기능 (커스텀 파형/웨이브테이블 포함)

## 빌드하기

CMake 3.22 이상과 C++17 컴파일러가 필요합니다. JUCE는 처음 configure할 때 `FetchContent`로 자동으로 받아오므로 따로 설치할 필요가 없습니다.

```bash
git clone <this-repo-url>
cd Openwave
cmake -S . -B build
cmake --build build --config Release
```

빌드 결과물(VST3 / AU / Standalone)은 `build/Openwave_artefacts/` 아래에 생성됩니다.

## 라이선스

Openwave는 **GNU General Public License v3.0**을 따릅니다 — [LICENSE](LICENSE) 참고.

이 프로젝트는 다음에 의존합니다:
- [JUCE](https://juce.com) (GPLv3 / 상용 라이선스 중 선택)
- [VST3 SDK](https://github.com/steinberg/vst3sdk) (GPLv3 / Steinberg 상용 라이선스 중 선택)

VST는 Steinberg Media Technologies GmbH의 상표이며, 유럽 및 기타 국가에 등록되어 있습니다.
