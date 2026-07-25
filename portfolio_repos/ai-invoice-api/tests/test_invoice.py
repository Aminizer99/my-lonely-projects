import pytest
from unittest.mock import patch
from fastapi.testclient import TestClient
from app.main import app
from app.models.schemas import InvoiceData

client = TestClient(app)

def test_root():
    response = client.get("/")
    assert response.status_code == 200
    assert "Welcome" in response.json()["message"]

def test_extract_invoice_unsupported_type():
    files = {'file': ('test.txt', b'fake text content', 'text/plain')}
    response = client.post("/api/v1/extract-invoice", files=files)
    assert response.status_code == 415
    assert "Unsupported file type" in response.json()["detail"]

def test_extract_invoice_file_too_large():
    # 5MB + 1 byte
    fake_large_content = b'0' * (5 * 1024 * 1024 + 1)
    files = {'file': ('large.jpg', fake_large_content, 'image/jpeg')}
    response = client.post("/api/v1/extract-invoice", files=files)
    assert response.status_code == 413
    assert "File too large" in response.json()["detail"]

def test_extract_invoice_success():
    mock_data = InvoiceData(
        vendor_name="Test Vendor",
        total_amount=150.50,
        date="2026-07-25",
        items_count=3
    )
    
    with patch("app.api.routers.invoice.extract_invoice_data") as mock_extract:
        # FastAPI endpoints wait on async functions, but patch auto-handles MagicMock
        # We need an AsyncMock for awaitable functions
        from unittest.mock import AsyncMock
        mock_extract.return_value = mock_data
        mock_extract.new_callable = AsyncMock
        mock_extract.side_effect = None # just to be safe
        
        # Correctly setting the return value for an async function
        mock_extract.return_value = mock_data
        if not hasattr(mock_extract, "await_count"):
            mock_extract.side_effect = AsyncMock(return_value=mock_data)

        files = {'file': ('test.pdf', b'fake content', 'application/pdf')}
        response = client.post("/api/v1/extract-invoice", files=files)
        
        assert response.status_code == 200
        res_json = response.json()
        assert res_json["status"] == "success"
        assert res_json["data"]["vendor_name"] == "Test Vendor"
        assert res_json["data"]["total_amount"] == 150.50
