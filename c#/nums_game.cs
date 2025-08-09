using System;

class Program {
    static void Main() {
        Random rnd = new Random();
        int points = 0;
        Console.WriteLine("Въведи числото, което виждаш! (5 рунда)");
        for (int i = 0; i < 5; i++) {
            int num = rnd.Next(1, 10);
            Console.Write($"Рунд {i+1}: {num} -> ");
            int guess = int.Parse(Console.ReadLine());
            if (guess == num) { Console.WriteLine("Правилно!"); points++; }
            else Console.WriteLine("Грешно!");
        }
        Console.WriteLine($"Твоят резултат: {points}/5");
    }
}
