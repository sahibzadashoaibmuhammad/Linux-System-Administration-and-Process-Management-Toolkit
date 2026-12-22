# 🖥️ Operating Systems (OS) Project

**A comprehensive Operating Systems coursework project implemented in C++ with complete documentation and presentation materials.**

## 📋 Table of Contents

* [Introduction](#-introduction)

* [Objectives](#-objectives)

* [Problem Statement](#-problem-statement)

* [Methodology](#-methodology)

* [Archive Specifications](#-archive-specifications)

* [Contributors](#-contributors)

* [Project Structure](#-project-structure)

* [File Manifest](#-file-manifest)

* [Getting Started](#-getting-started)

  * [Prerequisites](#prerequisites)

  * [Compilation & Execution](#compilation--execution)

* [Documentation & Resources](#-documentation--resources)

* [Academic Integrity](#-academic-integrity)

## 📖 Introduction

An Operating System (OS) serves as the critical intermediary between computer hardware and end-users, managing essential system resources such as CPU time, memory, storage, and input/output devices. This repository contains the complete submission package for our **Operating Systems (OS)** course project, archived in `16909,16896,16308_Os_project.zip`.

The project demonstrates core OS concepts through a modular **C++ implementation** (`main.cpp` and `helper.cpp`), accompanied by comprehensive academic deliverables including the major assignment document, a formal technical report, and presentation slides.

## 🎯 Objectives

The primary objectives of this project are to:

* **Apply Theoretical Concepts:** Bridge the gap between classroom OS theory and practical software implementation using C++.

* **Modular Software Design:** Structure the system cleanly by separating core logic (`main.cpp`) from auxiliary utility functions (`helper.cpp`).

* **Resource & Algorithm Analysis:** Implement, test, and evaluate the efficiency and correctness of the chosen OS mechanism(s).

* **Comprehensive Documentation:** Deliver clear, industry-standard technical documentation, assignment solutions, and presentation materials for peer and instructor review.

## ❓ Problem Statement

Understanding how modern operating systems handle low-level tasks—such as process scheduling, memory allocation, synchronization, or resource management—can be challenging when studied purely through theory. Without a hands-on implementation, it is difficult to observe how algorithms behave under varying workloads, edge cases, and resource constraints.

**This project addresses the need for a clear, interactive, and well-documented C++ implementation** that accurately models the targeted Operating Systems problem, validates its behavior through structured testing, and presents the results in an accessible format. *(Note: Replace or expand this line with your exact OS topic from `project report.pdf`.)*

## ⚙️ Methodology

Our project followed a structured, four-phase engineering approach:

1. **Requirement Analysis & Research**

   * Reviewed core OS concepts and assignment specifications outlined in `major assignment.docx`.

   * Defined system inputs, expected outputs, constraints, and evaluation metrics.

2. **System Design & Modularization**

   * Designed the program flow and logic before coding.

   * Divided the codebase into two files inside `C++ source code/`:

     * `main.cpp` for primary execution flow and core algorithms.

     * `helper.cpp` for reusable utility and support routines.

3. **Implementation & Testing**

   * Developed and compiled the application using standard C++ (GCC / G++ / MinGW).

   * Executed test cases to verify accuracy, handle edge cases, and ensure clean console output.

4. **Documentation & Presentation**

   * Compiled the methodology, design details, and final results into `project report.pdf`.

   * Summarized key findings and architecture in `16909_SahibzadaShoaibMuhammad_OSProject_Slides.pptx` for project defense.

## 📦 Archive Specifications

| Attribute | Details | 
| ----- | ----- | 
| **Package Name** | `16909,16896,16308_Os_project.zip` | 
| **MIME Type** | `application/zip` | 
| **Compressed Size** | `1,484,147 bytes` (\~1.42 MB) | 
| **Uncompressed Size** | `1,589,135 bytes` (\~1.52 MB) | 
| **Total Entries** | `7` (2 directories, 5 files) | 

## 👥 Contributors

| Student ID | Name | Role | 
| ----- | ----- | ----- | 
| **16909** | Sahibzada Shoaib Muhammad | Core Development & Presentation | 
| **16896** | *\[Add Member Name\]* | Development & Documentation | 
| **16308** | *\[Add Member Name\]* | Development & Testing | 

## 🗂️ Project Structure

```
16909,16896,16308_Os_project/
│
├── C++ source code/
│   ├── main.cpp                                            # Core implementation (28,375 bytes)
│   └── helper.cpp                                          # Utility functions (350 bytes)
│
├── 16909_SahibzadaShoaibMuhammad_OSProject_Slides.pptx     # Presentation deck (289,459 bytes)
├── major assignment.docx                                   # Major assignment doc (797,855 bytes)
└── project report.pdf                                      # Final project report (473,096 bytes)

```

## 📄 File Manifest

| File | Directory | Size (Bytes) | Description | 
| ----- | ----- | ----- | ----- | 
| `main.cpp` | `C++ source code/` | 28,375 | Primary C++ source file containing the core OS project logic. | 
| `helper.cpp` | `C++ source code/` | 350 | Supporting C++ file with auxiliary/helper functions. | 
| `major assignment.docx` | Root | 797,855 | Detailed assignment document outlining requirements and solutions. | 
| `project report.pdf` | Root | 473,096 | Formal technical report covering methodology, design, and results. | 
| `16909_SahibzadaShoaibMuhammad_OSProject_Slides.pptx` | Root | 289,459 | Slide deck used for the project presentation and defense. | 

## 🚀 Getting Started

### Prerequisites

Ensure you have the following installed on your system:

* **C++ Compiler:** GCC / G++ (Linux/macOS) or MinGW-w64 (Windows)

* **IDE (Optional):** Visual Studio Code, CLion, Code::Blocks, or Dev-C++

* **Office / PDF Tools:** Microsoft Office / LibreOffice and a PDF viewer to inspect documentation and slides

### Compilation & Execution

1. **Extract the archive:**

   ```
   unzip 16909,16896,16308_Os_project.zip
   
   ```

2. **Navigate to the source code folder:**

   ```
   cd "16909,16896,16308_Os_project/C++ source code"
   
   ```

3. **Compile the project:**

   ```
   g++ main.cpp helper.cpp -o os_project
   
   ```

   > **Note:** If `helper.cpp` is already included directly via `#include "helper.cpp"` inside `main.cpp`, compile with:
   >
   > ```
   > g++ main.cpp -o os_project
   > 
   > ```

4. **Run the executable:**

   * **Linux / macOS:**

     ```
     ./os_project
     
     ```

   * **Windows (PowerShell / CMD):**

     ```
     .\os_project.exe
     
     ```

## 📚 Documentation & Resources

All supporting documents are located in the root directory of the extracted archive:

* 📑 **Final Technical Report:** [`project report.pdf`](./project%20report.pdf)

* 📝 **Major Assignment:** [`major assignment.docx`](./major%20assignment.docx)

* 📊 **Presentation Slides:** [`16909_SahibzadaShoaibMuhammad_OSProject_Slides.pptx`](./16909_SahibzadaShoaibMuhammad_OSProject_Slides.pptx)

## ⚖️ Academic Integrity

This project was developed for educational purposes as part of the **Operating Systems** curriculum. If you reference or build upon this work, please provide proper attribution to **Group 16909, 16896, 16308**.