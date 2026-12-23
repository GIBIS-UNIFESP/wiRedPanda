# Makes the web app's start page from index.html and start_page_texts.json.
# Usage: cmake -DWASM_FILE=wiredpanda.wasm -DOUTPUT=index.html -P make_start_page.cmake

file(READ "${CMAKE_CURRENT_LIST_DIR}/index.html" page)
file(READ "${CMAKE_CURRENT_LIST_DIR}/start_page_texts.json" texts)
# For the progress bar: the server only tells the compressed size
file(SIZE "${WASM_FILE}" wasm_bytes)

string(REPLACE "@WASM_BYTES@" "${wasm_bytes}" page "${page}")
string(REPLACE "@TEXTS@" "${texts}" page "${page}")

file(WRITE "${OUTPUT}" "${page}")
