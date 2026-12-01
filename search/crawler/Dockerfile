FROM python:3.12-slim
WORKDIR /app
COPY pyproject.toml /app/pyproject.toml
COPY search/crawler/crawler.py /app/crawler.py
RUN pip install --no-cache-dir httpx beautifulsoup4
ENTRYPOINT ["python", "crawler.py"]
