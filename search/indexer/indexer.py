import argparse
import json
from pathlib import Path


def tokenize(text):
    return sorted(set(token.lower() for token in text.replace("/", " ").replace("-", " ").split() if len(token) > 1))


def index(input_path, output_path):
    source = Path(input_path)
    destination = Path(output_path)
    destination.parent.mkdir(parents=True, exist_ok=True)

    unique = {}
    if source.exists():
        with source.open("r", encoding="utf-8") as stream:
            for line in stream:
                if not line.strip():
                    continue
                document = json.loads(line)
                url = document["canonical_url"]
                if url in unique:
                    continue
                unique[url] = {
                    "url": url,
                    "title": document["title"],
                    "description": document["description"] or document["text"][:240],
                    "domain": document["domain"],
                    "language": document["language"],
                    "category": "web",
                    "crawl_timestamp": document["crawl_timestamp"],
                    "content_hash": document["content_hash"],
                    "keywords": tokenize(document["title"] + " " + document["text"][:1000]),
                }

    with destination.open("w", encoding="utf-8") as stream:
        for document in unique.values():
            stream.write(json.dumps(document, ensure_ascii=False) + "\n")

    return list(unique.values())


def main():
    parser = argparse.ArgumentParser(description="TORONGO independent index builder")
    parser.add_argument("--input", default="search/crawled.jsonl")
    parser.add_argument("--output", default="search/index.jsonl")
    args = parser.parse_args()
    documents = index(args.input, args.output)
    print(json.dumps({"indexed_documents": len(documents), "output": args.output}))


if __name__ == "__main__":
    main()
