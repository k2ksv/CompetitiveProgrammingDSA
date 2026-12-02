import java.util.Scanner

private val sc = Scanner(System.`in`)

private fun solve() {
    val h = sc.nextInt()
    val m = sc.nextInt()
    println(1440 - (h * 60 + m))
}

fun main() {
    if (sc.hasNextInt()) {
        var t = sc.nextInt()
        while (t-- > 0) {
            solve()
        }
    }
}