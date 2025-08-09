import random
import time

heroes = ["Петър", "Мая", "Гошо", "Кучето Бобо", "Дядо Коледа", "Роботът Пешо", "Баба Стойна", "Космонавтът Иван"]
places = ["в космоса", "в банята", "на Луната", "в метрото", "в Пловдив", "в супермаркета", "в джунглата", "в подземен бункер"]
actions = ["яде диня", "гони пица", "пее фалшиво", "танцува кючек", "програмира", "пази буркани", "кара скейтборд", "лови пеперуди"]
times = ["вчера", "днес", "утре", "след 100 години", "преди хиляда години", "по време на буря", "когато всички спяха"]
emotions = ["щастлив", "ядосан", "изненадан", "уплашен", "много горд", "крайно объркан"]
effects = ["💥", "😂", "🤯", "🎉", "🐒", "🍉"]

print("=== ГЕНЕРАТОР НА СУПЕР АБСУРДНИ ИСТОРИИ ===")
print("Натисни Ctrl+C, за да спреш\n")

try:
    while True:
        hero = random.choice(heroes)
        place = random.choice(places)
        action = random.choice(actions)
        time_when = random.choice(times)
        emotion = random.choice(emotions)
        effect = random.choice(effects)

        story = f"{effect} {time_when} {hero}, който беше {emotion}, {place} {action}! {effect}"
        print(story)
        time.sleep(1.5)
except KeyboardInterrupt:
    print("\nКрай на историите! 🎬")
