# HaldCLUT FilmN Presets

English version: [README.en.md](./README.en.md)

Коллекция профилей в формате Hald CLUT (Color Look-Up Table) для имитации цветопередачи различных пленочных стоков.

## Структура

Профили разложены по пути `<тип>/<производитель>/<ISO>/<направление>/<название>.png` (для `Minolta/` — `<ISO>/<направление>/<название>.png`). Большинство файлов — уровня 12 (1728×1728); редкие авторские профили снизу сделаны сразу на уровне 16 (4096×4096).

Направления (папки на английском): `Portrait`, `Landscape`, `Architecture`, `Universal`. Варианты `push`/`pull` одной плёнки лежат вместе в папке её направления; ч/б плёнки, будучи по большей части универсальными, сложены в `Universal`.

- `Black and White/` — черно-белые;</br>
- `Color/` — цветные;</br>
- `Minolta/` — отдельная папка для Konica Minolta (не цвет и не Ч/Б).

Варианты `push`/`pull` сохранены; в название добавлена ступень: `push +1`, `push +2`, `pull -1` (относительно номинального ISO стока).

## Предустановки

### Black and White

- **Fuji** — Neopan 1600 (ISO 1600), Neopan 1600 (ISO 800, pull -1), Neopan 1600 (ISO 3200, push +1), Neopan Acros 100 (ISO 100), Neopan Acros 100 (ISO 50, pull -1), Neopan Acros 100 (ISO 200, push +1), Neopan Acros 100 (ISO 400, push +2)
- **Ilford** — HP5 400 (ISO 400), HP5 400 (ISO 200, pull -1), HP5 400 (ISO 800, push +1), HP5 400 (ISO 1600, push +2), Delta 3200 (ISO 3200), Delta 3200 (ISO 1600, pull -1)
- **Kodak** — Tri-X 400 (ISO 400), Tri-X 400 (ISO 200, pull -1), Tri-X 400 (ISO 800, push +1), Tri-X 400 (ISO 1600, push +2), TMAX 3200 (ISO 3200), TMAX 3200 (ISO 1600, pull -1)

### Color

- **Fuji** — Superia 200 (ISO 200), Pro 400H (ISO 400), Pro 400H (ISO 200, pull -1), Pro 400H (ISO 800, push +1), Pro 400H (ISO 1600, push +2), Superia 1600 (ISO 1600), Superia 1600 (ISO 800, pull -1), Superia HG 1600 (ISO 1600)
- **Kodak** — Kodachrome 25 (ISO 25), Kodachrome 64 (ISO 64), Kodachrome 200 (ISO 200), Ektar 100 (ISO 100), Ektachrome E100 GX (ISO 100), Portra 160 (ISO 160), Portra 160 (ISO 320, push +1), Portra 160 (ISO 640, push +2), Portra 400 (ISO 400), Portra 400 (ISO 200, pull -1), Portra 400 (ISO 800, push +1), Portra 400 (ISO 1600, push +2), Portra 800 (ISO 800), Portra 800 (ISO 400, pull -1), Portra 800 (ISO 1600, push +1), ColorPlus 200 (ISO 200), ColorPlus 200 (ISO 100, pull -1), ColorPlus 200 (ISO 400, push +1), ColorPlus 200 (ISO 800, push +2), Gold 200 (ISO 200), Gold 200 (ISO 100, pull -1), Gold 200 (ISO 400, push +1), Gold 200 (ISO 800, push +2), Ultramax 400 (ISO 400), Royal Gold 400 (ISO 400), Vision3 500T (ISO 500)

### Minolta

- **Konica Minolta** — Centuria 200 (ISO 200) — самодельный профиль по описанию характеристик плёнки (естественные цвета, умеренный контраст, холодные тени, глубокие красные). Не официальный LUT.
- **Konica** — Centuria Super 400 (ISO 400), Centuria PRO 400 (ISO 400) — авторские профили уровня 16, см. ниже.

## Направления

- **Portrait** — Portra 160/400/800 (все варианты), Fuji Pro 400H (все варианты), Konica Centuria PRO 400.
- **Landscape** — Kodachrome 25/64/200, Ektar 100, Ektachrome E100 GX, Superia 200/1600, Kodak Royal Gold 400.
- **Architecture** — Kodak Vision3 500T, Fuji Superia HG 1600, Konica Centuria Super 400.
- **Universal** — Kodak Gold 200, ColorPlus 200, Ultramax 400, Konica Minolta Centuria 200 и все ч/б плёнки.

## Проверка каноничности

Краткая проверка того, насколько профили ведут себя как реальные плёнки:

- **Технически:** все 56 файлов — валидные HaldCLUT PNG; большинство уровня 12 (1728×1728), пять профилей уровня 16 (4096×4096): Ektar 100 и четыре легендарных стока ниже. Дублей по содержимому нет.
- **Ч/Б:** на выходе строго нейтральный серый (R=G=B) — как и положено монохромным эмульсиям.
- **Push/pull:** у вариантов `push` середины тона темнее и контрастнее, у `pull` — тени приподняты. Направление совпадает с реальной практикой проявки.
- **Push/pull для Gold 200 и ColorPlus 200** выведены тональным преобразованием из базовых CLUT’ов (в открытых наборах готовых вариантов нет): `push` уплотняет тени и середины, `pull` поднимает тени и снижает насыщенность. Это авторские варианты «в духе» проявки, а не профили, снятые с реальных кадров.
- **Нюансы:** профили из коллекции RawTherapee Film Simulation (Pat David и др.) и t3mujinpack сделаны «на глаз» по внешнему виду, а не измерены с реальных кадров. HaldCLUT задаёт только глобальную цветовую/тоновую кривую — в нём нет зерна, ореолов и зависимости отклика от экспозиции.
- **Что подправлено:** у Kodachrome 25/64/200, Ektar 100 и Superia HG 1600 в исходных наборах была занижена насыщенность (0.7–0.87×), хотя реальные стоки яркие. Повысили хрому и углубили тени — теперь отклик ~1.04–1.17×, ближе к характеру этих плёнок.
- **Прочее:** у Portra разброс 0.85–1.17× — это в пределах характера семейства. Варианты `pull -1` с ISO 100 для Gold 200 и ColorPlus 200 оставлены без изменений. Воспринимайте профили как «в духе плёнки», а не как точное совпадение.
- **Konica Minolta Centuria 200** — авторская интерпретация по описанию стока, не эталонный профиль.

## Редкие легендарные плёнки (уровень 16)

Эти четыре профиля сгенерированы заново из identity 16-го уровня — готовых открытых HaldCLUT для них нет. Параметры взяты из даташитов и обзоров, то есть это описание характера стока, а не измерение с реального кадра:

- **Kodak Royal Gold 400** — премиальный любительский сток 90-х: тёплый золотистый баланс, насыщенные красные/оранжевые/жёлтые, средне-высокий контраст, мягкий выход в светах.
- **Kodak Vision3 500T** — киноплёнка ECN-2, баланс 3200 K: широкий диапазон, глубокие тени с малым зерном, плавный переход в светах, точные цвета; в сканах обычно холодные тени и тёплые света.
- **Konica Centuria Super 400** — редкая японская цветная негативка: яркие, но не «усиленные» цвета, плотные красные/зелёные/жёлтые/голубые, бодрый, но не чрезмерный контраст, лёгкий пурпурный оттенок.
- **Konica Centuria PRO 400** — портретная профессиональная плёнка: нейтральный серый баланс, мягкая низкоконтрастная градация, естественные тона кожи, мелкое зерно, насыщенные красные.

![all-film](./screenshots/kyoto_all-film.jpg)

<a rel="license" href="https://creativecommons.org/licenses/by-sa/4.0/"><img alt="Creative Commons License" style="border-width:0" src="https://i.creativecommons.org/l/by-sa/4.0/88x31.png" /></a><br />This work is licensed under a <a rel="license" href="https://creativecommons.org/licenses/by-sa/4.0/">Creative Commons Attribution-ShareAlike 4.0 International License</a>. Источники и лицензии upstream-профилей: [ATTRIBUTION.md](./ATTRIBUTION.md).

*Товарные названия, которые могут встречаться в именах файлов HaldCLUT, приведены только в информационных целях. Они служат лишь для информирования пользователя, какой пленочный сток данное изображение HaldCLUT призвано воспроизвести. Иной способ передать эту информацию, кроме как использовать товарное название, отсутствует, и мы считаем это честным использованием. Ни издатель, ни авторы не связаны с компаниями-владельцами товарных знаков и ими не одобрены.*

## Инструкция по установке в ART & RawTherapee

![1-screenshot](./screenshots/1s.png)
![2-screenshot](./screenshots/2s.png)
![3-screenshot](./screenshots/3s.png)
