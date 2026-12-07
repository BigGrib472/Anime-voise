Плагин для «аниме-голоса»: pitch up + вибрато + сатурация + яркость.

## Скачать готовый плагин

1. Открой вкладку **Actions** в репозитории.
2. Выбери последний успешный билд (зелёная галочка ✅).
3. Внизу в разделе **Artifacts** скачай:
   - `AnimeVoice-VST3-Windows` — для Windows
   - `AnimeVoice-VST3-macOS` — для macOS
4. Распакуй архив — внутри `Anime Voice.vst3`.
5. Windows: скопируй в `C:\Program Files\Common Files\VST3\`
   macOS: скопируй в `/Library/Audio/Plug-Ins/VST3/`
6. В FL Studio: **Options → Manage plugins → Find more plugins**.

## Параметры

| Параметр      | Что делает                        | Рекомендую |
|---------------|-----------------------------------|------------|
| Pitch         | Сдвиг тона в полутонах            | +4…+7      |
| Brightness    | Верхний шельф (яркость)           | 0.6–0.7    |
| Drive         | Мягкий tanh-сатуратор             | 0.1–0.3    |
| Mix           | Dry/Wet                           | 1.0        |
| Vibrato Rate  | Скорость вибрато                  | 5–6 Гц     |
| Vibrato Depth | Глубина вибрато                   | 0.1–0.3    |
| Output        | Выходная громкость                | 0          |

## Рецепт для «аниме-голоса»

Pitch = **+5**, Brightness = **0.65**, Drive = **0.15**, Mix = **1.0**,
Vibrato Rate = **5.5**, Vibrato Depth = **0.15**, Output = **0**.
