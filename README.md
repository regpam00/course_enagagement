## 📊 Course Engagement System & Analytics Dashboard

A modular, console-based C++ analytics application that tracks weekly study habits across four academic categories and evaluates active learning performance. Using 2D arrays and pointer arithmetic, the dashboard dynamically adjusts engagement scoring thresholds across eight distinct academic tiers—from Elementary School to Graduate and Professional programs.

## ✨ Key Features

* 🎯 Adaptive Academic Tier Profiles: Evaluates daily engagement scores against customized benchmarks across 8 academic levels (Elementary, Middle, High School, Undergraduate, Graduate, Professional, Certificate, and Non-Degree).
* 🧮 Active vs. Passive Learning Formula: Computes a daily engagement score comparing hands-on application against passive study:
  
		$$\text{Engagement Score} = (\text{Practice} + \text{Project}) - (\text{Lecture} + \text{Reading})$$

* ⏱️ Flexible Time Logging & Unit Conversion: Accepts daily logs in either minutes or hours, automatically converting hourly entries into standardized minute totals.
* 📈 Dual Reporting Views:
  	- Activity Totals & Summaries: Aggregates weekly minutes per category alongside percentage breakdowns of total study allocation.
 	- Daily Performance Dashboard: Displays a 7-day breakdown of total time, net engagement score, and dynamic performance labels (High :slightly_smiling_face:, Medium :neutral_face:, and  Low :frowning_face:).
* 🛡️ Stream Buffer Input Sanitization: Implements a custom clearInputBuffer() handler to trap non-numeric inputs, symbols, and negative values without infinite loops or crashes.


## 📐 Scoring Thresholds by Academic Tier

| Academic Tier | High Engagement (High :slightly_smiling_face:) | Medium Engagement (Medium :neutral_face:) | Low Engagement (Low :frowning_face:) |
|---|---|---|---|
| Elementary School | ≥ 20 | -10 to 19 | < -10 |
| Middle School | ≥ 35 | -5 to 34 | < -5 |
| High School | ≥ 45 | 0 to 44 | < 0 |
| Undergraduate University | ≥ 75 | 15 to 74 | < 15 |
| Graduate School | ≥ 120 | 40 to 119 | < 40 |
| Professional School | ≥ 140 | 50 to 139 | < 50 |
| Certificate Program | ≥ 50 | 10 to 49 | < 10 |
| Non-Degree Seeker | ≥ 30 | -15 to 29 | < -15 |


## 🖥️ Sample Console Output


### 🚀 Getting Started


Prerequisites

• A C++ compiler such as g++ (MinGW on Windows, Xcode Command Line Tools on macOS, or GCC on Linux).

Compilation & Execution

1. Clone the repository<br/>
   	bash<br/>
	git clone https://github.com/regpam00/course-engagement-dashboard.git<br/>
	cd course-engagement-dashboard


2. Compile the source file<br/>
	bash<br/>
	g++ course_engagement_system.cpp -o course_engagement_system

3. Run the program<br/>
	• Windows (PowerShell / CMD): PowerShell<br/>
	.\course_engagement_system.exe

	• macOS / Linux: bash<br/>
	./course_engagement_system


## 🛠️ Technologies & Concepts Used

* Language: C++ (iostream, iomanip)
* Core Concepts: Pointer arithmetic (*(oneDayRow + i)), 2D array traversal, modular function decomposition, const-correctness, stream state recovery (cin.clear()), and formatted CLI table rendering.

## 🎓 Author & Project Context

* Developer: Regine Pamphile
* Academic Context: Final Project for COP 1334 – Introduction to C++ Programming at Miami Dade College (Summer 2026)
* Focus: Applying pointer arithmetic, multi-dimensional data structures, and defensive input validation to build a configurable student analytics tool.
