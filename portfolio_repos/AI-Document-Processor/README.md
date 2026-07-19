# AI-Powered Document Processing Agent

## Overview
This repository contains a modern **Robotic Process Automation (RPA)** solution powered by Agentic AI. The `processor.py` script acts as an autonomous agent that monitors a directory for incoming documents, uses Large Language Models (LLMs) to intelligently parse unstructured text, and exports structured data into a CSV format.

## Core Features
*   **Directory Monitoring:** Continuously watches a designated `input/` folder for new files.
*   **AI Data Extraction:** Utilizes the Google Gemini API to perform semantic extraction of entities (Vendor Name, Date, Total Amount, Items).
*   **Structured Output (JSON schema):** Forces the LLM to return strictly typed JSON via Pydantic schemas, ensuring data integrity.
*   **Automated Reporting:** Appends the extracted insights into an `output/extracted_data.csv` report.

## Tech Stack
*   **Language:** Python 3
*   **AI Integration:** `google-genai` SDK
*   **Data Validation:** `pydantic`

## How it Bridges Legacy to Modern RPA
Traditional RPA systems (like those built on AutoHotkey or macro recorders) rely on fixed coordinates or rigid string matching. This project demonstrates the evolution of automation: using AI to handle unstructured, dynamic data that legacy systems fail to process.

## Setup & Usage
1. Install dependencies: `pip install -r requirements.txt`
2. Set your API key: `set GEMINI_API_KEY=your_api_key`
3. Run the agent: `python processor.py`
4. Drop any text file into the `input/` folder and watch the AI process it autonomously!
