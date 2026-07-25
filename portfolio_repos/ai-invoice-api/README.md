# AI Agent API Service: Invoice Extractor

A production-ready REST API that transforms unstructured invoice text into structured JSON data using the Gemini AI model. Built with FastAPI and Docker.

## Features
- **Clean Architecture**: Separated routing, services, and configuration.
- **AI Integration**: Powered by Google's latest `google-genai` SDK and `gemini-3-flash-preview`.
- **Validation**: Strict input and output validation using Pydantic.
- **Dockerized**: Ready for cloud deployment via Docker.

## Usage
Send a POST request to `/api/v1/extract-invoice` with a `.pdf`, `.jpg`, or `.png` file:
```bash
curl -X POST "http://localhost:8000/api/v1/extract-invoice" \
  -H "accept: application/json" \
  -H "Content-Type: multipart/form-data" \
  -F "file=@sample_invoice.pdf"
```
