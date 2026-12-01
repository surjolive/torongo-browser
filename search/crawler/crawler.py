import argparse
import hashlib
import json
import time
from collections import deque
from pathlib import Path
from urllib.parse import urljoin, urlparse
from urllib.robotparser import RobotFileParser

import httpx
from bs4 import BeautifulSoup


class Crawler:
    def __init__(self, user_agent="TorongoCrawler/0.1", timeout=10.0):
        self.user_agent = user_agent
        self.timeout = timeout
        self.visited = set()
        self.robots = {}

    def can_fetch(self, url):
        parsed = urlparse(url)
        base = f"{parsed.scheme}://{parsed.netloc}"
        if base not in self.robots:
            robots = RobotFileParser()
            robots.set_url(urljoin(base, "/robots.txt"))
            try:
                robots.read()
            except Exception:
                return True
            self.robots[base] = robots
        return self.robots[base].can_fetch(self.user_agent, url)

    def crawl(self, seeds, output, max_pages=50, max_depth=2):
        queue = deque((seed, 0) for seed in seeds)
        records = []

        with httpx.Client(follow_redirects=True, timeout=self.timeout, headers={"User-Agent": self.user_agent}) as client:
            while queue and len(records) < max_pages:
                url, depth = queue.popleft()
                normalized = url.split("#", 1)[0]
                if normalized in self.visited or depth > max_depth or not self.can_fetch(normalized):
                    continue
                self.visited.add(normalized)

                try:
                    response = client.get(normalized)
                    response.raise_for_status()
                    content_type = response.headers.get("content-type", "")
                    if "text/html" not in content_type.lower():
                        continue
                except httpx.HTTPError:
                    continue

                soup = BeautifulSoup(response.text, "html.parser")
                title = soup.title.string.strip() if soup.title and soup.title.string else urlparse(normalized).netloc
                description_tag = soup.find("meta", attrs={"name": "description"})
                description = description_tag.get("content", "").strip() if description_tag else ""
                canonical_tag = soup.find("link", attrs={"rel": "canonical"})
                canonical = urljoin(str(response.url), canonical_tag["href"]) if canonical_tag and canonical_tag.get("href") else str(response.url)

                for tag in soup(["script", "style", "noscript"]):
                    tag.decompose()
                main_text = " ".join(soup.stripped_strings)
                content_hash = hashlib.sha256(main_text.encode("utf-8")).hexdigest()

                records.append({
                    "url": canonical,
                    "title": title,
                    "description": description,
                    "text": main_text,
                    "domain": urlparse(canonical).netloc,
                    "language": detect_language(main_text),
                    "crawl_timestamp": int(time.time()),
                    "content_hash": content_hash,
                    "canonical_url": canonical,
                })

                if depth < max_depth:
                    for link in soup.find_all("a", href=True):
                        next_url = urljoin(str(response.url), link["href"]).split("#", 1)[0]
                        parsed_next = urlparse(next_url)
                        if parsed_next.scheme in ("http", "https") and parsed_next.netloc == urlparse(normalized).netloc:
                            if next_url not in self.visited:
                                queue.append((next_url, depth + 1))

        output = Path(output)
        output.parent.mkdir(parents=True, exist_ok=True)
        with output.open("w", encoding="utf-8") as stream:
            for record in records:
                stream.write(json.dumps(record, ensure_ascii=False) + "\n")
        return records


def detect_language(text):
    bengali = sum("\u0980" <= character <= "\u09ff" for character in text)
    return "bn" if bengali > len(text) * 0.15 else "en"


def main():
    parser = argparse.ArgumentParser(description="TORONGO respectful web crawler")
    parser.add_argument("--seed", action="append", required=True)
    parser.add_argument("--output", default="search/crawled.jsonl")
    parser.add_argument("--max-pages", type=int, default=50)
    parser.add_argument("--max-depth", type=int, default=2)
    args = parser.parse_args()

    crawler = Crawler()
    records = crawler.crawl(args.seed, args.output, args.max_pages, args.max_depth)
    print(json.dumps({"crawled_documents": len(records), "output": args.output}))


if __name__ == "__main__":
    main()
