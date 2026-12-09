/// Design Pattern:
///     Adapter

/// Adaptee (classe non modificabile, sistema di gestione 
/// delle luci da parte di un sistema di terze parti)
class SDKThirdPart {
    fun turnOnLights() {
        println("[SDKThirdPart]: turnOnLights() chiamato")
    }
    
    fun turnOffLights() {
        println("[SDKThirdPart]: turnOffLights() chiamato")
    }
}

/// Target (come viene gestito all'interno della nostra 
/// app lo spegnimento/accensione delle luci)
interface LightSystem {
    fun turnOn(): Unit
    fun turnOff(): Unit
}

/// Adapter (la classe che adattera' il sistema della classe
/// ThirdPart con il nostro sistema)
class AdapterSDKThirdPart(
    private val thirdPart: SDKThirdPart
): LightSystem {
    override fun turnOff(): Unit {
        thirdPart.turnOffLights()
    }

    override fun turnOn(): Unit {
        thirdPart.turnOnLights()
    }
}

class MainSystem: LightSystem {
    override fun turnOff(): Unit {
        println("[MainSystem] turning OFF lights")
    }

    override fun turnOn(): Unit {
        println("[MainSystem] turning ON lights")
    }
}

fun main() {
    val mainSystem = MainSystem()
    val thirdPart = AdapterSDKThirdPart(SDKThirdPart())
    
    mainSystem.turnOn()
    thirdPart.turnOn()
    
    mainSystem.turnOff()
    thirdPart.turnOff()
}