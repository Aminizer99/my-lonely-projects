from pydantic_settings import BaseSettings, SettingsConfigDict
from typing import List

class Settings(BaseSettings):
    PROJECT_NAME: str = "AI Invoice Extractor API"
    API_V1_STR: str = "/api/v1"
    GEMINI_API_KEY: str
    CORS_ORIGINS: List[str] = ["http://localhost", "http://localhost:8000"]

    model_config = SettingsConfigDict(env_file=".env", env_file_encoding="utf-8", extra="ignore")

settings = Settings()
