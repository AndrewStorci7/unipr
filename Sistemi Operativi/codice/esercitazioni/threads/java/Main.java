package java;
import java.util.concurrent.*;

class Task implements Runnable {
    public void run() {
        System.err.println("[Task]: Run chiamato");
    }
}

public class Main {

    public static void main(String[] args) {
        
        if (args.length < 1) {
            System.err.println("Usage:\n\tjava Main <INT>");
            System.exit(1);
        }

        // numero di task da eseguire concorrentemente
        int numTasks = Integer.parseInt(args[0].trim());

        // creo il gruppo (pool) di Thread
        ExecutorService pool = Executors.newCachedThreadPool();

        // per ogni task viene creato un thread
        for (int i = 0; i < numTasks; ++i) {
            pool.execute(new Task());
        }

        pool.shutdown();

    }

}