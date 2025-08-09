puts "=== Игра: Познай числото ==="
number = rand(1..100)
tries = 0

loop do
  print "Въведи число от 1 до 100: "
  guess = gets.to_i
  tries += 1

  if guess < number
    puts "Твърде малко!"
  elsif guess > number
    puts "Твърде голямо!"
  else
    puts "Поздравления! Позна числото #{number} за #{tries} опита."
    break
  end
end
