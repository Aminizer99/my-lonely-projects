import datetime
from pydantic import BaseModel
from typing import Optional

class InvoiceData(BaseModel):
    vendor_name: str
    total_amount: float
    date: datetime.date
    items_count: int

class ExtractorResponse(BaseModel):
    status: str
    filename: str
    data: Optional[InvoiceData] = None
    error: Optional[str] = None
