import java.util.Objects

/// Design Pattern: 
///     Factory Method
///

/// Interfaccia dei prodotti
interface Product {
    val name: String 
    val price: Float
}

/// Classi concreta dell'interfaccia "Prodotto"
class Meat(
    override val name: String,
    override val price: Float,
    var isVegan: Boolean = false
): Product {
    override fun hashCode(): Int {
        return Objects.hash(name, price, isVegan)
    }
    
    override fun equals(other: Any?): Boolean {
        if (other === this) return true
        if (other !is Meat) return false
        
        return other.name == name && other.price == price && other.isVegan == isVegan
    }

    override fun toString(): String {
        return "Meat(name=$name, price=${price}E, isVegan=$isVegan)"
    }
}

class Fish(
    override val name: String,
    override val price: Float,
): Product {
    override fun hashCode(): Int {
        return Objects.hash(name, price)
    }
    
    override fun equals(other: Any?): Boolean {
        if (other === this) return true
        if (other !is Fish) return false
        
        return other.name == name && other.price == price
    }

    override fun toString(): String {
        return "Fish(name=$name, price=${price}E)"
    }
}

/// Interfaccia Factory per la creazione dei prodotti
interface ProductFactory {
    val products: MutableMap<Product, Int>
    fun createProduct(name: String, price: Float): Product
    fun showProducts(): Unit
}

/// Classi concrete dell'interfaccia "ProductFactory"
class MeatFactory: ProductFactory {

    override val products = mutableMapOf<Product, Int>() 

    override fun createProduct(name: String, price: Float): Product {
        val product = Meat(name, price)

        products[product] = (products[product] ?: 0) + 1        

        return product 
    }

    override fun showProducts(): Unit {
        products.forEach { it -> println("${it.key}\t\t${it.value}") }
    }
}

class FishFactory: ProductFactory {
    
    override val products = mutableMapOf<Product, Int>() 
    
    override fun createProduct(name: String, price: Float): Product {
        val product = Fish(name, price)

        products[product] = (products[product] ?: 0) + 1        

        return product 
    }

    override fun showProducts(): Unit {
        products.forEach { it -> println("${it.key}\t\t${it.value}") }
    }
}

val meatFactory = MeatFactory()
val fishFactory = FishFactory()

fun main(args: Array<String>) {
    
    var input: Int
    
    do {
        println("---------------------------")
        println("Azioni possibili (-1 per uscire):")
        println("\t1- Aggiungi un nuovo prodotto")
        println("\t2- Visualizza la lista dei prodotti")
        print("> ")
        input = readln().toIntOrNull() ?: -1
        
        if (input != -1) {
            exec(input)
        }
        
    } while (input != -1)
}

fun exec(input: Int) = when (input) {
    1 -> {
        var select: Int
        do {
            println("Seleziona un tipo di prodotto (-1 per tornare indietro):")
            println("\t1- Meat")
            println("\t2- Fish")
            print("> ")
            select = readln().toIntOrNull() ?: -1
            
            if (select != -1) {
                print("Inserisci il nome del prodotto: ")
                var name: String = readlnOrNull() ?: "Prodotto generico"
                print("Inserisci il prezzo del prodotto: ")
                var price: Float = readln().toFloatOrNull() ?: 10.0f
                
                when (select) {
                    1 -> meatFactory.createProduct(name, price)
                    2 -> fishFactory.createProduct(name, price)
                    else -> throw IllegalArgumentException("Unknown expression")
                }
                
                println("$name ($price) aggiunta correttamente!")
                select = -1
            }
        } while (select != -1)
    }
    2 -> {
        println("Lista dei prodotti: ")
        meatFactory.showProducts()
        fishFactory.showProducts()
    }
    else -> println("Input non valido")
}   