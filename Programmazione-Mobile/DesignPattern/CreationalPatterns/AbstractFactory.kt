/// Design Pattern: 
///     Abstract Factory

/// Inerfacce dei prodotti astratti
interface Component { 
    val rounded: Float 
    val width: Float 
    val height: Float 
}
interface Button: Component { 
    fun click(): Any 
    fun render(): Unit 
}
interface Div: Component { val color: String } 
interface Window: Component

class MainButton(
    override val rounded: Float = 10f,
    override val height: Float = 10f,
    override val width: Float = 30f,
): Button {
    override fun click(): Unit {
        println("Button clicked (${height}H x ${width}W)")
    }

    override fun render(): Unit {
        println("Rendering")
    }

    override fun toString(): String {
        return "MainButton(rounded=$rounded, width=$width, height=$height)"
    }
}

class MainDiv(
    override val rounded: Float = 10f,
    override val height: Float = 200f,
    override val width: Float = 100f,
    override val color: String = "white"
): Div {
    override fun toString(): String {
        return "MainDiv(rounded=$rounded, width=$width, height=$height, color=$color)"
    }
}

class MainWindow(
    override val rounded: Float = 0f,
    override val height: Float = 1080f,
    override val width: Float = 1920f,
): Window {
    override fun toString(): String {
        return "MainWindow(rounded=$rounded, width=$width, height=$height)"
    }
}

/// Abstract factories
interface AbstractFactory {
    fun createButton(): Button
    fun createDiv(): Div
    fun createWindow(): Window
} 

class MainFactory: AbstractFactory {
    override fun createButton(): Button {
        return MainButton()
    }

    override fun createWindow(): Window {
        return MainWindow()
    }

    override fun createDiv(): Div {
        return MainDiv()
    }
}

val mainFactory = MainFactory()

fun main() {

    val btn = mainFactory.createButton()
    println(btn)
    btn.click()
    btn.render()
    
    val div = mainFactory.createDiv()
    println(div)
    
    val window = mainFactory.createWindow()
    println(window) 
}