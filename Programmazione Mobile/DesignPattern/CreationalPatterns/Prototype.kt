/// Design Pattern:
///     Prototype

interface Prototype {
    fun clone(): Prototype
}

class Paper(
    val name: String
): Prototype {
    override fun clone(): Prototype {
        return Paper(name)
    }

    override fun toString(): String {
        return "Paper(name=$name)"
    }
}

class Book(
    val title: String,
    val pages: Int 
): Prototype {
    override fun clone(): Prototype {
        return Book(title, pages)
    }
    
    override fun toString(): String {
        return "Book(title=$title, pages=$pages)"
    }
}


fun main() {
    val prototypes = mutableListOf<Prototype>()
    val book = Book("Libro della giungla", 200)
    val paper = Paper("Can Machines Think ?")
    prototypes.add(book)
    prototypes.add(paper)
    prototypes.add(book.clone())
    
    prototypes.forEach { it -> println(it) }   
}