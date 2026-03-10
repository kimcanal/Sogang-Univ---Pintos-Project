# 🖥️ Pintos Project for CSE4070(Operating System) - Sogang Univ

![Language](https://img.shields.io/badge/language-C-blue) ![Course](https://img.shields.io/badge/Course-Operating%20System-green) ![School](https://img.shields.io/badge/School-Sogang%20Univ-red)

서강대학교 운영체제(CSE4070) 과목의 프로젝트 제출물 아카이브입니다.

## 📝 개요

이 저장소는 제가 학기 중에 수행한 Pintos 프로젝트의 소스 코드와 보고서를 포함하고 있습니다.
저는 **x86 미니 PC 서버** 환경에서 작업했으며, 학기 중에는 학교의 `cspro` 서버를 통해 과제를 수행하게 됩니다.

> ⚠️ **ARM Mac (Apple Silicon) 유저 필독**
>
> **ARM** 유저분들이 Pintos를 돌리려면 Docker로 x86 가상화(에뮬레이션)를 해야 하는데, **절대 권장하지 않습니다.**
> 배터리 소모가 극심하고 속도가 매우 느립니다. x86 환경을 구해서 하시는 것을 추천합니다.

🔗 Official Pintos Documentation

---

## 📂 프로젝트 구성

본 과목에서는 실제 Pintos 문서의 순서와는 **다른 순서**로 프로젝트를 진행합니다.

| 순서  |      프로젝트명      | 설명                                                          | 비고                         |
| :---: | :------------------: | :------------------------------------------------------------ | :--------------------------- |
| **1** | **User Program (1)** | Argument passing, Syscall 등 가장 기본적인 기능 구현          | 💯 아마 만점                  |
| **2** | **User Program (2)** | File System, Synchronization 등 (1)에서 다루지 않은 기능 추가 | 📉 조금 감점 (multi-oom 관련) |
| **3** |     **Threads**      | Pintos 공식 문서상의 첫 번째 프로젝트                         |                              |
| **4** |  **Virtual Memory**  | 가상 메모리 구현                                              | 💔 반타작 (학점 하락의 주범)  |

### 📊 체감 난이도
> **Threads (3) << User Prog (2) <<<< User Prog (1) <<<<<< Virtual Memory (4)**

적어도 첫번째 프로젝트는 스스로 힘으로 해보시길 꼭 권장드립니다.

---

## 📦 제출물 포함 내역

각 프로젝트 폴더에는 다음 내용이 포함되어 있습니다.
- `src/`: 소스 코드
- `보고서`: 구현 내용 및 상세 설명

제 기억이 맞다면, Virtual Memory를 제외한 3개의 프로젝트는 거의 만점을 받았습니다.
g
보고서에 구현 상세 내용이 기술되어 있으니 참고하시기 바랍니다. :D