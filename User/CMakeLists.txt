cmake_minimum_required(VERSION 3.22)

# Zdefiniuj listę, która będzie przechowywać nazwy bibliotek użytkownika
set(USER_LIBS "")

# --- 1. Biblioteka interfejsu dla wszystkich nagłówków użytkownika ---
# To świetna praktyka - jedna biblioteka zarządzająca wszystkimi ścieżkami Inc
add_library(user_headers INTERFACE)
target_include_directories(user_headers INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/Hardware_config/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/Libs/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/Tests/Inc
)

# --- 2. Biblioteki obiektowe dla kodu źródłowego ---

# Moduł Hardware_config
# Użyj cudzysłowów dla pewności i popraw ścieżkę
file(GLOB_RECURSE HW_SRC "Hardware_config/Src/*.c")
# Stwórz bibliotekę tylko jeśli znaleziono pliki .c
if(HW_SRC)
    add_library(hw_init OBJECT ${HW_SRC})
    # Twoja biblioteka będzie potrzebowała dostępu do HAL, więc linkujemy ją z nagłówkami
    target_link_libraries(hw_init PUBLIC user_headers stm32cubemx)
    # Dodaj bibliotekę do listy, którą przekażemy wyżej
    list(APPEND USER_LIBS hw_init)
endif()

# Moduł Libs
file(GLOB_RECURSE LIB_SRC "Libs/Src/*.c")
if(LIB_SRC)
    add_library(libs OBJECT ${LIB_SRC})
    target_link_libraries(libs PUBLIC user_headers stm32cubemx)
    list(APPEND USER_LIBS libs)
endif()

# Moduł Tests
file(GLOB_RECURSE TEST_SRC "Tests/Src/*.c")
if(TEST_SRC)
    add_library(tests OBJECT ${TEST_SRC})
    target_link_libraries(tests PUBLIC user_headers stm32cubemx)
    list(APPEND USER_LIBS tests)
endif()

# --- 3. Połączenie z główną aplikacją ---
# Przekaż finalną listę zdefiniowanych bibliotek do nadrzędnego CMakeLists.txt
set(USER_LIBS ${USER_LIBS} PARENT_SCOPE)
