class Player
  attr_accessor :health, :inventory

  def initialize
    @health = 100
    @inventory = []
  end

  def alive?
    @health > 0
  end
end

def encounter(player)
  event = rand(1..3)
  case event
  when 1
    puts "Намираш лечебна билка!"
    player.inventory << "лекарство"
  when 2
    puts "Срещаш зъл гоблин!"
    fight(player)
  when 3
    puts "Нищо интересно се случва."
  end
end

def fight(player)
  enemy_health = 50
  puts "Битка започва!"

  while player.alive? && enemy_health > 0
    puts "Удряш врага."
    enemy_health -= rand(10..20)
    puts "Врагът има #{enemy_health} живот."

    if enemy_health <= 0
      puts "Победил си врага!"
      return
    end

    damage = rand(5..15)
    player.health -= damage
    puts "Врагът те удря за #{damage} щети. Твоят живот: #{player.health}"

    unless player.alive?
      puts "Погинал си в битка!"
      exit
    end
  end
end

player = Player.new
puts "=== Ролева игра с инвентар ==="

5.times do |i|
  puts "\nСцена #{i+1}:"
  encounter(player)
  puts "Твоят живот: #{player.health}, Инвентар: #{player.inventory.join(', ')}"
end

puts "Приключението завърши! Твоят живот: #{player.health}"
