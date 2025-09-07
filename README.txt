```markdown
# MiniSearchEngine

## Overview

MiniSearchEngine is a modular, C++17 console-based search engine supporting Boolean search, phrase queries, ranked retrieval (BM25), auto-completion, clustering, and a performance dashboard.

## Architecture

```
+-----------------------+
|      CLI Interface     | <-- User input: queries, suggestions, metrics
+-----------+-----------+
            |
            v
+-----------------------+
|       Query Parser    | (parser.cpp)
+-----------------------+
            |
            v
+---------------------------------------+
|            Index Layer                 |
|  - Trie (Boolean Search) (trie.cpp)  |
|  - PhraseIndex (phrase_index.cpp)     |
|  - BM25 Index (bm25_index.cpp)        |
|  - SuggestIndex (Auto-complete)       |
+---------------------------------------+
            |
            v
+-----------------------+
|    Postprocessing     | (clustering, metrics)
+-----------------------+
            |
            v
+-----------------------+
|      Output Layer      |
+-----------------------+
```

## Features

- Boolean Search with AND, OR, NOT
- Phrase Search with positional indexes
- Ranked Retrieval using BM25
- Auto-completion suggestions with prefix trie
- Search result clustering based on shared top terms
- Performance dashboard measuring indexing time, query latency, and memory

## File Roles

| File                      | Purpose                              |
|---------------------------|------------------------------------|
| main.cpp                  | Main stub                          |
| reversed_index_main.cpp   | Main CLI app integrating features  |
| bm25_main.cpp             | BM25 ranked retrieval main         |
| utilities.cpp/h           | Helper functions                   |
| tokenizer.cpp/h           | Tokenizes and handles stopwords    |
| trie.cpp/h                | Trie inverted index implementation |
| parser.cpp/h              | Boolean query parser               |
| eval.h                    | Evaluate Boolean AST on Trie       |
| phrase_index.cpp/h        | Phrase search positional index     |
| suggest_index.cpp/h       | Auto-completion prefix trie        |
| cluster.cpp/h             | Result clustering logic             |
| metrics.cpp/h             | Metrics collection                 |
| dashboard.cpp/h           | Memory usage monitoring             |
| test_*.cpp                | Unit tests                         |

## Build

```
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Run

```
./reversed_index ../data/corpus
# During prompt:
# - Boolean queries: apple AND banana
# - Phrase queries: "quick brown fox"
# - Suggestions: SUGGEST app
# - Show metrics: METRICS
```

## Testing

Run unit tests:

```
./test_trie
./test_parser
./test_phrase
./test_suggest
```

## Metrics Endpoint

Type `METRICS` at prompt to get JSON performance info:

```
{
  "index_build_time_ms": 123.4,
  "num_queries": 10,
  "average_query_time_ms": 5.7,
  "peak_memory_kb": 20480
}
```

---

MiniSearchEngine combines classical IR algorithms with performance monitoring to deliver a flexible research platform suitable for embedding or extension.

