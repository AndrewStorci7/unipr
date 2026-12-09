/// Design Pattern:
///     Singleton

/// utilizzando la keyword `object`
/// definiamo un singleton in Kotlin
object Database {
    
    val connections = mutableListOf<String>()
    
    fun connect(dbname: String, host: String = "localhost", port: Int = 3306) {
        if (!connections.contains(dbname)) {
            println("[*] Nuovo db aggiunto alle connessioni")
            connections.add(dbname)
        }
        println("[+] Connecting to database {dbname=$dbname, host=$host, port=$port}...")
    }
    
    fun disconnect(dbname: String) {
        if (connections.contains(dbname)) {
            connections.remove(dbname)
            println("[-] Disconnecting to database \"$dbname\" ...")
        } else {   
            println("[Error] Nesun database trovato per \"$dbname\"")
        }
    }
}

fun main() {
    Database.connect("prova")
    Database.disconnect("ciccio")
    
    Database.connect("prova")
    Database.connect("diogay")
    
    Database.disconnect("diogay")
}