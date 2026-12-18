# Подключение PVZ-BOX к исходникам

Полный оригинальный движок не хранится в этом репозитории. Чтобы перенести модули в архив исходников, скопируй содержимое каталога `pvz-src` из этой ветки в одноимённый каталог исходников с сохранением структуры (объединяя каталоги, не заменяя всё дерево).

Ключевые файлы:
- `pvz-src/Lawn/CustomItems.h`
- `pvz-src/Lawn/ActiveItemRuntime.h`
- `pvz-src/Lawn/ActiveItemRules.h`
- `pvz-src/Lawn/GearEffects.h`
- `pvz-src/Lawn/CrateShop.h`
- `pvz-src/Lawn/PlayerLoadout.h`
- `pvz-src/Lawn/WaveDirector.h`
- `pvz-src/Lawn/RoguelikeSession.h`
- `pvz-src/Lawn/RoguelikeRun.h`
- `pvz-src/Lawn/PvzBoxSave.h`
- `pvz-src/Lawn/System/PvzBoxSaveStore.h` (header-only; не требует добавлять новый .cpp в проект сборки)

Затем из корня исходников применить hook-и профиля:

```sh
patch -p1 < integration/PLAYERINFO_SAVE_HOOKS.patch
```

Патч:
- добавляет `PvZCustom::ShopState mPvzBoxShop` в PlayerInfo;
- загружает отдельный файл после штатного профиля (и при отсутствии штатного файла);
- сохраняет отдельный файл при SaveDetails;
- удаляет его при удалении пользователя;
- сбрасывает PVZ-BOX state в PlayerInfo::Reset.

Патч проверен через `patch --dry-run` на исходном архиве. Файлы сохраняются отдельно в `userdata/pvz-box-user{id}.dat`; штатный `user{id}.dat` не изменяется.

**Это пока не полная интеграция режима:** Board, StoreScreen, меню и игровые эффекты ещё не подключены. CMake в корне GitHub-ветки собирает только изолированные тесты логики, не полный EXE.
