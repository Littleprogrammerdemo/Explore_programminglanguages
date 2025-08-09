type Question = { q: string, a: string };

let questions: Question[] = [
  { q: "Кой е столицата на България?", a: "София" },
  { q: "Колко крака има една котка?", a: "4" },
  { q: "Какъв цвят е небето?", a: "син" }
];

let score = 0;
for (let question of questions) {
  let ans = prompt(question.q);
  if (ans?.toLowerCase() === question.a.toLowerCase()) {
    alert("Правилно!");
    score++;
  } else {
    alert(`Грешно! Верният отговор е: ${question.a}`);
  }
}
alert(`Твоят резултат: ${score}/${questions.length}`);
