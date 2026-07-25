import logging
from fastapi import APIRouter, UploadFile, File, HTTPException, status
from app.models.schemas import ExtractorResponse
from app.services.ai_extractor import extract_invoice_data

logger = logging.getLogger(__name__)
router = APIRouter()

ALLOWED_MIME_TYPES = ["image/jpeg", "image/png", "application/pdf"]
MAX_FILE_SIZE = 5 * 1024 * 1024  # 5 MB

@router.post("/extract-invoice", response_model=ExtractorResponse)
async def extract_invoice(file: UploadFile = File(...)):
    # 1. Validation: File Type
    if file.content_type not in ALLOWED_MIME_TYPES:
        raise HTTPException(
            status_code=status.HTTP_415_UNSUPPORTED_MEDIA_TYPE,
            detail="Unsupported file type. Please upload a PDF, JPG, or PNG invoice."
        )
    
    # 2. Validation: File Size (DoS Protection)
    if file.size and file.size > MAX_FILE_SIZE:
        raise HTTPException(
            status_code=status.HTTP_413_CONTENT_TOO_LARGE,
            detail="File too large. Maximum allowed size is 5MB."
        )
    
    try:
        content_bytes = await file.read()
        
        # Double check actual read size just in case file.size was not accurate
        if len(content_bytes) > MAX_FILE_SIZE:
            raise HTTPException(
                status_code=status.HTTP_413_CONTENT_TOO_LARGE,
                detail="File too large. Maximum allowed size is 5MB."
            )
            
    except HTTPException:
        raise
    except Exception as e:
        logger.error(f"Error reading file {file.filename}: {e}")
        raise HTTPException(
            status_code=status.HTTP_400_BAD_REQUEST,
            detail="Could not read the uploaded file."
        )

    # 3. Process with AI and safe error handling
    try:
        data = await extract_invoice_data(content_bytes, file.content_type)
        return ExtractorResponse(status="success", filename=file.filename, data=data)
    except Exception as e:
        # Information Leak Protection: Log actual error, return generic message
        logger.error(f"AI Extraction failed for {file.filename}: {str(e)}")
        return ExtractorResponse(
            status="error", 
            filename=file.filename, 
            error=f"Gagal memproses faktur: {str(e)}"
        )
