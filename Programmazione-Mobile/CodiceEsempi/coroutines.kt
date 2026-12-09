import kotlin.coroutines.*
    
fun main() {
    
    println("Start")
    
    runBlocking {
        println("Start coroutine")
        launch {
            delay(1000)
            println("Coroutine finished")
        }
    }
    
    println("End")
    
}