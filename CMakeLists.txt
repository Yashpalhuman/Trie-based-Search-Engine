cmake_minimum_required(VERSION 3.15)
project(MiniSearchEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source sets
set(COMMON_SRC
    src/utilities.cpp
    src/tokenizer.cpp
)
set(TRIE_SRC
    src/trie.cpp
)
set(BM25_SRC
    src/bm25_index.cpp
)
set(PARSER_SRC
    src/parser.cpp
)
set(PHRASE_SRC
    src/phrase_index.cpp
)
set(SUGGEST_SRC
    src/suggest_index.cpp
)
# Add at top with sources 
set(CLUSTER_SRC
    src/cluster.cpp
)
# Add dependencies
set(EXTRA_SRC
    src/metrics.cpp
    src/dashboard.cpp
)

# Main drivers
add_executable(main
    src/main.cpp
    ${COMMON_SRC}
    ${TRIE_SRC} 
)
add_executable(reversed_index
    src/reversed_index_main.cpp
    ${COMMON_SRC}
    ${TRIE_SRC}
    ${PARSER_SRC}
    ${PHRASE_SRC}
)
add_executable(bm25
    src/bm25_main.cpp
    ${COMMON_SRC}
    ${BM25_SRC}
)

# Unit tests
add_executable(test_trie
    src/test_trie.cpp
    ${TRIE_SRC}
    ${PARSER_SRC}
)

add_executable(test_parser
    src/test_parser.cpp
    ${TRIE_SRC}
    ${PARSER_SRC}
)
add_executable(test_phrase
    src/test_phrase.cpp
    ${PHRASE_SRC}
    ${COMMON_SRC} 
)
add_executable(test_suggest
    src/test_suggest.cpp
    ${SUGGEST_SRC}
)

# Include directories for all targets
target_include_directories(main PRIVATE src)
target_include_directories(reversed_index PRIVATE src)
target_include_directories(bm25 PRIVATE src)
target_include_directories(test_trie PRIVATE src)
target_include_directories(test_parser PRIVATE src)
target_include_directories(test_phrase PRIVATE src)
target_include_directories(test_suggest PRIVATE src)
target_include_directories(reversed_index PRIVATE src)

# CMake test configuration
enable_testing()
add_test(NAME TrieUnitTests    COMMAND test_trie)
add_test(NAME ParserUnitTests  COMMAND test_parser)
add_test(NAME PhraseUnitTests  COMMAND test_phrase)
add_test(NAME SuggestionTests COMMAND test_suggest)

target_sources(reversed_index PRIVATE ${SUGGEST_SRC})
target_sources(reversed_index PRIVATE ${PHRASE_SRC} ${CLUSTER_SRC})
target_sources(reversed_index PRIVATE ${EXTRA_SRC})