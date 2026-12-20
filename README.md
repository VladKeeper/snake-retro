# Snake Retro

Кроссплатформенная «Змейка» для Windows, Linux и браузера. Ядро написано на C++17 с использованием SDL2. Правила игры вынесены в отдельный скрипт Lua 5.4.

[Задание](https://github.com/true-grue/kisport/blob/main/pract/project.md) · [Сборки и тесты в GitHub Actions](https://github.com/VladKeeper/snake-retro/actions/workflows/build.yml)

## Быстрый запуск на Windows через CMD

Игра открывается в отдельном графическом окне. **VS Code и среда разработки Visual Studio не требуются.** При первом запуске нужно собрать игру из исходного кода.

### Что установить

- [Git для Windows](https://git-scm.com/downloads/win).
- [CMake](https://cmake.org/download/) версии 3.21 или новее. При установке добавьте CMake в `PATH`.
- [Build Tools for Visual Studio 2022](https://visualstudio.microsoft.com/downloads/) с рабочей нагрузкой «Разработка классических приложений на C++». Нужны компилятор MSVC v143 для x64 и x86 и Windows SDK.

При первой сборке нужен интернет. CMake автоматически загрузит исходники Lua 5.4.8 и SDL2 2.32.10.

### Первый запуск Windows x64

Нажмите **Win + R**, введите `cmd` и нажмите **Enter**. Проверьте доступность инструментов.

```cmd
git --version
cmake --version
```

Выполняйте команды по порядку. Дождитесь завершения каждой команды. Если возникла ошибка, устраните её перед следующим шагом.

```cmd
cd /d "%USERPROFILE%"
git clone https://github.com/VladKeeper/snake-retro.git
cd snake-retro
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\snake.exe
```

Команда `git clone` создаёт папку проекта. Если репозиторий уже скачан, перейдите в папку с `CMakeLists.txt` и начните с `cmake -S`.

CMake подготавливает папку `build`, затем собирает игру и программу для тестирования. При успешной проверке CTest выводит `100% tests passed, 0 tests failed out of 2`. Последняя команда запускает игру.

### Повторный запуск

Если вы использовали путь из примера, в новом окне CMD достаточно двух команд.

```cmd
cd /d "%USERPROFILE%\snake-retro"
.\build\Release\snake.exe
```

Можно также открыть `snake.exe` из папки `build\Release` двойным щелчком. При переносе игры сохраните рядом с исполняемым файлом каталог `scripts` с файлом `snake.lua`.

## Управление и правила

| Клавиша | Действие |
| --- | --- |
| ← ↑ → ↓ | Изменить направление движения |
| R | Начать заново, в том числе после проигрыша |
| Esc | Выйти из игры на Windows и Linux |

Змейка начинает движение вправо на поле 16 × 12 клеток. Голова светло-зелёная, еда красная. Каждая порция еды приносит одно очко и увеличивает длину змейки на одну клетку. Разворот на 180° запрещён. Столкновение со стеной или своим телом завершает партию. Чтобы победить, заполните всё поле.

Счёт отображается в заголовке окна или над полем в браузере. В браузере щёлкните по игровому полю и используйте английскую раскладку для клавиши **R**.

## Другие варианты сборки

### Windows x86 (32 бита)

Из корня того же репозитория выполните команды в CMD. Для другой архитектуры используется отдельная папка `build32`, чтобы сохранить настройки сборки x64.

```cmd
cmake -S . -B build32 -G "Visual Studio 17 2022" -A Win32
cmake --build build32 --config Release
ctest --test-dir build32 -C Release --output-on-failure
.\build32\Release\snake.exe
```

### Linux (Ubuntu)

Для запуска игры нужен графический сеанс. Пример сборки с поддержкой X11 на Ubuntu 22.04 или новее.

```sh
sudo apt update
sudo apt install git build-essential cmake libx11-dev libxext-dev
git clone https://github.com/VladKeeper/snake-retro.git
cd snake-retro
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
ctest --test-dir build --output-on-failure
./build/snake
```

### Браузер (WebAssembly)

**Готовая сборка.** В [GitHub Actions](https://github.com/VladKeeper/snake-retro/actions/workflows/build.yml) откройте успешный запуск и скачайте артефакт `snake-web`, если он доступен. Для скачивания войдите в GitHub. Распакуйте архив и откройте терминал в папке с `snake.html`, `snake.js`, `snake.wasm` и `snake.data`. Запустите локальный сервер с помощью Python 3.

```sh
python -m http.server 8000 --bind 127.0.0.1
```

**Сборка из исходников.** Установите и активируйте [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html). В GitHub Actions используется версия 4.0.10. Из корня репозитория выполните следующие команды.

```sh
emcmake cmake -S . -B build-web
cmake --build build-web
python -m http.server 8000 --bind 127.0.0.1 --directory build-web
```

В обоих случаях откройте [http://127.0.0.1:8000/snake.html](http://127.0.0.1:8000/snake.html). Оставьте терминал открытым на время игры. Для остановки сервера нажмите **Ctrl + C**. Если Python 3 доступен под именем `py` в Windows или `python3` в Linux, замените `python` соответствующей командой.

## Устройство проекта

| Файл | Назначение |
| --- | --- |
| [src/main.cpp](src/main.cpp) | Создание окна, ввод с клавиатуры, игровой цикл, вызовы Lua и отрисовка через SDL2 |
| [scripts/snake.lua](scripts/snake.lua) | Координаты змейки, движение, еда, счёт, столкновения и перезапуск |
| [CMakeLists.txt](CMakeLists.txt) | Подключение зависимостей, настройка сборок и регистрация тестов |
| [web.html](web.html) | Шаблон страницы с игровым полем и счётом |
| [tests/runner.cpp](tests/runner.cpp) | Запуск тестовых Lua-скриптов без графического окна |
| [tests/unit.lua](tests/unit.lua) | Проверки отдельных игровых ситуаций |
| [tests/properties.lua](tests/properties.lua) | Проверка свойств при случайных последовательностях команд |
| [.github/workflows/build.yml](.github/workflows/build.yml) | Автоматическая сборка и тестирование на GitHub |

Ядро получает команды клавиатуры через SDL2. Когда с предыдущего шага прошло не менее 150 мс, C++ вызывает функцию Lua `step(key)` через Lua C API. Скрипт вычисляет координаты новой головы и проверяет столкновения. При обычном движении хвост удаляется, при поедании еды он остаётся на месте.

Для отрисовки C++ запрашивает у Lua содержимое каждой клетки через `cell(x, y)`, а также читает `score` и `status`. Один и тот же скрипт используется на всех платформах. В браузере Emscripten упаковывает скрипт в виртуальную файловую систему и передаёт управление кадрами браузеру.

## Тестирование

CTest запускает два набора проверок игровой логики без открытия окна.

- **unit** проверяет рост и начисление очков, запрет разворота, столкновения со стеной и телом, перезапуск после проигрыша.
- **properties** выполняет 500 воспроизводимых сценариев до 100 шагов каждый. Проверяются движение на одну клетку, границы поля, отсутствие пересечений, размещение еды и зависимость длины от счёта. Длина змейки всегда равна счёту плюс три.

При каждом `push` и `pull request` GitHub Actions собирает Windows x64, Windows x86, Linux и WebAssembly. На Windows и Linux запускаются оба набора тестов. Для браузера сохраняется артефакт `snake-web`. Управление и отрисовку в браузере проверяют вручную. В папке распакованного артефакта запускать CTest не требуется.

## Если запуск не удался

| Сообщение | Что проверить |
| --- | --- |
| Команда `cmake` не найдена | Откройте новую CMD после установки CMake или используйте Developer Command Prompt for VS 2022 с установленным CMake. |
| `Could not find any instance of Visual Studio` | Проверьте установку Build Tools 2022 с компонентами C++ и Windows SDK. |
| `does not appear to contain CMakeLists.txt` | Выполните `dir` в CMD и перейдите в папку, где лежит `CMakeLists.txt`. |
| Ошибка загрузки Lua или SDL2 | Проверьте доступ к `www.lua.org` и `github.com`, затем повторите настройку CMake. |
| `cannot open scripts/snake.lua` | Запустите игру из корня проекта или из каталога с исполняемым файлом и папкой `scripts`. |
