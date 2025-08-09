questions = {
  "Столицата на България?" => "София",
  "Какво е 5 + 7?" => "12",
  "Как се казва роботът в твоя код?" => "Пешо"
}

score = 0
puts "=== Мини викторина ==="

questions.each do |q, ans|
  print "#{q} "
  answer = gets.chomp.downcase
  if answer == ans
    puts "Правилно!"
    score += 1
  else
    puts "Грешно! Отговорът е #{ans}."
  end
end

puts "Твоят резултат: #{score} от #{questions.size}"
