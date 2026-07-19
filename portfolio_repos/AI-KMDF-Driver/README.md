# AI-Augmented KMDF Development

## Overview
This repository contains a custom Windows Kernel-Mode Driver Framework (KMDF) project, developed primarily through **Agentic AI Orchestration**. The objective of this project was to leverage Large Language Models (LLMs) to accelerate the research, architecture design, and low-level debugging of a C++ kernel driver.

## The AI Integration Process
Developing kernel drivers requires deep understanding of the Windows API, memory management, and IRQL levels. Instead of traditional manual coding, I acted as the **System Architect and Prompt Engineer**, orchestrating AI agents to:
1. **Generate Boilerplate & Logic:** Prompting AI to construct the core driver logic and I/O control (IOCTL) handling.
2. **Iterative Debugging:** Feeding BSOD (Blue Screen of Death) dump analyses and compilation errors back into the LLM to autonomously generate patches.
3. **Library Integration:** Integrating `interception.lib` for low-level input device manipulation based on AI-synthesized documentation.

## Tech Stack
*   **Language:** C/C++
*   **Framework:** Windows KMDF (Kernel-Mode Driver Framework)
*   **Methodology:** AI-Driven Development / Prompt Engineering

## Key Takeaways
This project demonstrates my ability to manage complex, low-level system requirements and translate them into actionable prompts for AI agents, resulting in a functional, highly specialized piece of software achieved in a fraction of the traditional development time.
