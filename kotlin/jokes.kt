fun main() {
    val jokes = listOf(
        "Why don’t scientists trust atoms? Because they make up everything!",
        "I told my wife she was drawing her eyebrows too high. She looked surprised.",
        "Why did the scarecrow win an award? Because he was outstanding in his field!",
        "What do you call fake spaghetti? An impasta!"
    )
    val joke = jokes.random()
    println("Here’s a dad joke for you:\n$joke")
}
