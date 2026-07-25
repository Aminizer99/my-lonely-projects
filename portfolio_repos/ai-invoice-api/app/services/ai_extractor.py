import json
import logging
from google import genai
from tenacity import retry, stop_after_attempt, wait_exponential
from app.models.schemas import InvoiceData
from app.core.config import settings

logger = logging.getLogger(__name__)

client = genai.Client(api_key=settings.GEMINI_API_KEY)

@retry(stop=stop_after_attempt(3), wait=wait_exponential(multiplier=1, min=2, max=10), reraise=True)
async def extract_invoice_data(file_bytes: bytes, mime_type: str) -> InvoiceData:
    logger.info(f"Extracting invoice data via async Gemini API... (MIME: {mime_type})")
    prompt = """
    You are an AI data extraction agent. Extract the following information from the provided invoice document (image or pdf):
    - vendor_name: (string) The name of the vendor or store.
    - total_amount: (float) The total amount of the invoice. Output pure numbers only, without any currency symbols (e.g., 150.50).
    - date: (string) The date of the invoice, strictly formatted as YYYY-MM-DD (ISO8601).
    - items_count: (integer) Number of items purchased.
    """
    
    try:
        from google.genai import types
        response = await client.aio.models.generate_content(
            model='gemini-3-flash-preview',
            contents=[
                types.Part.from_bytes(data=file_bytes, mime_type=mime_type),
                prompt
            ],
            config={
                'response_mime_type': 'application/json',
                'response_schema': InvoiceData,
            },
        )
        
        extracted_data = json.loads(response.text)
        return InvoiceData(**extracted_data)
    except Exception as e:
        logger.error(f"Failed to process document with AI: {str(e)}")
        raise Exception(f"Failed to process document with AI: {str(e)}")
