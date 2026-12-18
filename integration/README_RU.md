# Подключение сохранения PVZ-BOX к профилю

Ветка содержит отдельный сериализатор и файловое хранилище. Исходный архив движка не находится целиком в этой GitHub-ветке, поэтому два небольших hook-а в PlayerInfo поставляются патчем.

Из корня исходников применить:

```sh
patch -p1 < integration/PLAYERINFO_SAVE_HOOKS.patch
```

Патч:
- добавляет `PvZCustom::ShopState mPvzBoxShop` в PlayerInfo;
- загружает отдельный файл после штатного профиля;
- сохраняет отдельный файл при SaveDetails;
- удаляет его при удалении пользователя;
- сбрасывает PVZ-BOX state в PlayerInfo::Reset.

Нужные `CrateShop.h`, `PvzBoxSave.h` и `System/PvzBoxSaveStore.{h,cpp}` уже находятся в соответствующих каталогах ветки. Не заменяйте штатный `user{id}.dat`: PVZ-BOX использует отдельный файл.
