import time
import os

dance_moves = [
    r"""
      \o/    Rock your body!
       |
      / \  
    """,
    r"""
       o/    Rock your body!
      /|  
      / \  
    """,
    r"""
      \o     Come on, come on!
       |\  
      / \  
    """,
    r"""
       o/    Come on, come on!
      <|   
      / \  
    """,
]

lyrics = [
    "I wanna rock your body",
    "Rock your body",
    "Come on",
    "Come on",
]

def clear_screen():
    os.system('cls' if os.name == 'nt' else 'clear')

def rock_your_body_beat():
    print("🎵 Rock Your Body - Beat Loop 🎵\n")
    time.sleep(1)

    for i in range(40):  # loop more times for a longer dance
        clear_screen()
        print(dance_moves[i % len(dance_moves)])
        
        line = lyrics[i % len(lyrics)]
        print(line)
        
        time.sleep(0.7)
    
    print("\n🕺 Keep rocking! 💃")

if __name__ == "__main__":
    rock_your_body_beat()
