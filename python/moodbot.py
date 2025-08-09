
import random
import time

greetings = [
    "Здрасти! Как мина денят ти?",
    "Хей! Как се чувстваш днес?",
    "Здравей — готов ли си за малко забавно диагностициране?"
]

questions = [
    ("Колко часа спа снощи?", int),
    ("Пиеш ли кафе днес? (да/не)", str),
    ("Оцени настроението си от 1 до 10:", int)
]

profiles = [
    ("Котка на дивана", "Спокойно и лениво — време за дрямка 🐱"),
    ("Кофеинова ракета", "Енергия в излишък — пази чашата! 🚀"),
    ("Панда в отпуск", "Меко, бавно и сладко — шоколад? 🐼"),
    ("Офис нинджа", "Продуктивен, но със странни паузи ⚔️"),
    ("Хипстер художник", "Креативно и малко хаотично 🎨")
]

ascii_art = {
    "Котка на дивана": "(=^.^=)",
    "Кофеинова ракета": "<(^_^)>",
    "Панда в отпуск": "ʕ•ᴥ•ʔ",
    "Офис нинджа": "(-_-) zzz",
    "Хипстер художник": "✎✦"
}

def ask():
    print(random.choice(greetings))
    answers = {}
    for q, t in questions:
        while True:
            ans = input(q + " ").strip()
            try:
                if t is int:
                    val = int(ans)
                else:
                    val = ans.lower()
                answers[q] = val
                break
            except ValueError:
                print("Моля въведи правилен формат.")
    return answers

def decide(ans):
    score = 0
    hours = ans[questions[0][0]]
    if hours >= 8:
        score += 2
    elif hours >= 5:
        score += 1
    else:
        score -= 1

    coffee = ans[questions[1][0]]
    if coffee in ("да", "yes", "y"):
        score += 2

    mood = ans[questions[2][0]]
    score += (mood - 5) // 2

    # map score to profile
    if score <= 0:
        choice = profiles[0]
    elif score <= 2:
        choice = profiles[2]
    elif score <= 4:
        choice = profiles[1]
    elif score <= 6:
        choice = profiles[3]
    else:
        choice = profiles[4]
    return choice

def main():
    answers = ask()
    profile, desc = decide(answers)
    print("\nТвоя профил: ", profile)
    print(desc)
    print(ascii_art.get(profile, ""))
    print("\n(Беше анализирано бързо — усмихни се!)")

if __name__ == "__main__":
    main()
