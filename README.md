# Enterprise Software & Systems Engineering Portfolio

### Muhammad Amin Hidayatullah, S.Kom.
**Enterprise Software Engineer | Systems & Manufacturing IT**  
Malang & Sidoarjo, East Java, Indonesia  

[![Portfolio](https://img.shields.io/badge/Live_Portfolio-Netlify-00C7B7?style=flat&logo=netlify&logoColor=white)](https://m-amin-hidayatullah.netlify.app/)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-Profile-0A66C2?style=flat&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/muhammad-a-447416113/)
[![Email](https://img.shields.io/badge/Email-Contact_Me-EA4335?style=flat&logo=gmail&logoColor=white)](mailto:aminizer.work@gmail.com)

---

## Overview

Central repository documenting engineering architectures, applied AI microservices, low-level systems programming, and automation engines. Designed for high reliability, deterministic execution, and seamless integration into enterprise manufacturing workflows.

## Featured Engineering Projects

### 1. AI Invoice Extractor API Service
*Applied AI, Microservices & Data Engineering*  
**Stack:** Python, FastAPI, Docker, Google Gemini API, Pydantic, REST APIs  
🔗 **[Inspect Source Code](https://github.com/Aminizer99/Dokumentasi-Project/tree/main/portfolio_repos/ai-invoice-api)**

- **Deterministic Schema Extraction:** Enforces strictly-typed JSON schemas using Pydantic and Gemini API, converting unstructured commercial invoice documents into structured records.
- **Asynchronous Architecture:** High-throughput REST API microservice with comprehensive HTTP 422 payload validation.
- **Production Containerization:** Fully containerized with Docker for predictable, scalable deployment across cloud and on-premise infrastructure.

---

### 2. Windows 64-bit Kernel Driver & Crash Analysis
*Low-Level Systems & Kernel Programming*  
**Stack:** C, C++, Windows KMDF, Windows Driver Kit, WinDbg  
🔗 **[Inspect Source Code](https://github.com/Aminizer99/Dokumentasi-Project/tree/main/portfolio_repos/AI-KMDF-Driver)**

- **KMDF Architecture:** Engineered a 64-bit Windows Kernel-Mode Driver in C and C++ to handle System IOCTL dispatch routines and virtual memory management.
- **Crash Dump Diagnostics:** Conducted root-cause analysis on BSOD crash dumps using WinDbg, tracing thread execution stacks to diagnose and resolve race conditions.
- **Kernel-to-User Communication:** Designed structured I/O control pathways for secure communication between user-mode applications and the kernel space.

---

### 3. Desktop Automation State Machine Engine
*Deterministic Automation & Win32 Systems*  
**Stack:** AutoHotkey, Win32 API, State Machine Logic, Dynamic INI Configuration  
🔗 **[Inspect Source Code](https://github.com/Aminizer99/Dokumentasi-Project/tree/main/portfolio_repos/Autonomous-Input-Scripts)**

- **State Machine Architecture:** Built a deterministic automation utility utilizing structured state machine branching to execute complex multi-step data entry workflows across non-API desktop applications.
- **Dynamic Configuration:** Decoupled business logic from runtime inputs via INI file parsing, ensuring maintainability without altering core automation scripts.
- **Error Recovery:** Implemented defensive state verification to prevent UI desynchronization during batch processing.

---

## Flagship Enterprise Experience (Sanitized Showcase)

### PT Kayu Mebel Indonesia — IT Software Engineer
*August 2026 – Present*

Architected native shop-floor execution cockpits on **SAP S/4HANA NetWeaver Business Server Pages (BSP)**, governing manufacturing operations across the factory floor:

- **Color Panel Management Cockpit (`ZBSP_COLOR_PMC`):** Engineered physical panel dual-lifecycle governance enforcing 365 days for Master MCPs and 180 days for Production PCPs, backed by a hard gatekeeper blocking uncertified panels and handheld Zebra RFID scanner integration across 8 finishing lines with 96 rack slots per line cabinet.
- **Paint Mixing Centre Automation (`ZBSP_COLOR_MIX`):** Automated paint mixing operations for active ZPGF production orders, implementing dynamic BOM explosion via `CS_BOM_EXPL_MAT_V2`, furniture surface coating calculations, flexible batch sizing from 25 kg to 200 kg, and weight input validation within ±2.0% tolerance.
- **NetWeaver Performance Engineering:** Implemented ABAP view partitioning and sub-millisecond SAP Shared Memory INDX buffering, replacing 1,200 hidden DOM nodes with an on-demand JavaScript Card Builder to slash HTTP payload from 2.55 MB to < 300 KB.

> *Proprietary enterprise source code, plant identifiers, and business data are protected under NDA. Interactive UI previews and technical architecture details are available on my [Interactive Portfolio]([https://muhammad-amin-porto.netlify.app/](https://m-amin-hidayatullah.netlify.app/)).*

---

## Technical Arsenal

| Domain | Technologies & Capabilities |
| :--- | :--- |
| **Enterprise & ERP** | SAP S/4HANA, SAP Business One, SAP BSP, ABAP Core, HANA SQL, Service Layer, BAPIs, RFCs, PP, MM, SD |
| **Programming Languages** | C, C++, C# .NET, PHP Laravel, Python, SQL, JavaScript ES6+, HTML5, CSS3 |
| **Hardware & IoT Interfacing** | Zebra Handheld RFID Scanners, Keyboard Wedge HID, Weighing Scale Interfacing, Industrial Barcodes |
| **Systems & DevOps** | Docker Containerization, FastAPI, RESTful APIs, Git, GitHub, WinDbg, Windows KMDF, Pydantic |

---

## Contact & Profile

- **Interactive Portfolio:** [muhammad-amin-porto.netlify.app](https://muhammad-amin-porto.netlify.app/)
- **LinkedIn:** [linkedin.com/in/muhammad-a-447416113](https://www.linkedin.com/in/muhammad-a-447416113/)
- **Direct Email:** [aminizer.work@gmail.com](mailto:aminizer.work@gmail.com)
