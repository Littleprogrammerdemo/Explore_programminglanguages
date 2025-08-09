words = ["ябълка", "компютър", "програмиране", "робот", "загадка"]
word = words.sample
guessed = Array.new(word.length, "_")
attempts_left = 6
used_letters = []

puts "=== Игра: Бесеница ==="
puts "Познай думата: #{guessed.join(' ')}"

while attempts_left > 0 && guessed.include?("_")
  print "Въведи буква: "
  letter = gets.chomp.downcase

  if used_letters.include?(letter)
    puts "Вече използва тази буква!"
    next
  end

  used_letters << letter

  if word.include?(letter)
    word.chars.each_with_index do |ch, i|
      guessed[i] = ch if ch == letter
    end
    puts "Добре! Думата: #{guessed.join(' ')}"
  else
    attempts_left -= 1
    puts "Грешка! Оставащи опити: #{attempts_left}"
  end
end

if guessed.include?("_")
  puts "Загуби! Думата беше: #{word}"
else
  puts "Поздравления! Позна думата: #{word}"
end
