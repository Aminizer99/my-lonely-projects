import os
import csv
import json
import time
from google import genai
from pydantic import BaseModel

# Initialize the Gemini API client
# Make sure to set the GEMINI_API_KEY environment variable
client = genai.Client()

INPUT_DIR = "input"
OUTPUT_FILE = "output/extracted_data.csv"

# Define the expected structured output format using Pydantic
class InvoiceData(BaseModel):
    vendor_name: str
    total_amount: str
    date: str
    items_count: int

def setup_directories():
    os.makedirs(INPUT_DIR, exist_ok=True)
    os.makedirs(os.path.dirname(OUTPUT_FILE), exist_ok=True)
    
    # Initialize CSV if it doesn't exist
    if not os.path.exists(OUTPUT_FILE):
        with open(OUTPUT_FILE, mode='w', newline='', encoding='utf-8') as f:
            writer = csv.writer(f)
            writer.writerow(["Filename", "Vendor Name", "Total Amount", "Date", "Items Count"])

def process_document(filepath):
    print(f"\n[AI Agent] Analyzing new document: {filepath}...")
    with open(filepath, 'r', encoding='utf-8') as f:
        content = f.read()
    
    prompt = f"""
    You are an AI data extraction agent. Extract the following information from the document text:
    - Vendor Name
    - Total Amount
    - Date
    - Number of items purchased
    
    Document Text:
    {content}
    """
    
    try:
        # Call the LLM to extract structured JSON data
        response = client.models.generate_content(
            model='gemini-3-flash-preview',
            contents=prompt,
            config={
                'response_mime_type': 'application/json',
                'response_schema': InvoiceData,
            },
        )
        
        # Parse the JSON response
        extracted_data = json.loads(response.text)
        return extracted_data
    except Exception as e:
        print(f"[Error] Failed to process {filepath}: {e}")
        return None

def main():
    setup_directories()
    print(f"🤖 AI Automation Agent Started.")
    print(f"📂 Watching directory '{INPUT_DIR}' for new documents...")
    print("Press Ctrl+C to stop.")
    
    processed_files = set()
    
    try:
        while True:
            for filename in os.listdir(INPUT_DIR):
                if filename.endswith(".txt") and filename not in processed_files:
                    filepath = os.path.join(INPUT_DIR, filename)
                    data = process_document(filepath)
                    
                    if data:
                        with open(OUTPUT_FILE, mode='a', newline='', encoding='utf-8') as f:
                            writer = csv.writer(f)
                            writer.writerow([
                                filename, 
                                data.get('vendor_name', 'N/A'), 
                                data.get('total_amount', 'N/A'), 
                                data.get('date', 'N/A'), 
                                data.get('items_count', 0)
                            ])
                        print(f"✅ Extracted data: {data}")
                        print(f"💾 Saved to {OUTPUT_FILE}")
                    
                    processed_files.add(filename)
            
            # Sleep before checking again (simulating a cron job or watcher loop)
            time.sleep(3)
    except KeyboardInterrupt:
        print("\nStopping AI Agent. Goodbye!")

if __name__ == "__main__":
    main()
