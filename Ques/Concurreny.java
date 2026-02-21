import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.ConcurrentLinkedDeque;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.Semaphore;
import java.util.concurrent.atomic.AtomicInteger;
import java.util.concurrent.locks.Lock;
import java.util.concurrent.locks.ReentrantLock;
import java.util.function.IntConsumer;

/// Print Zero Even Odd
class ZeroEvenOdd
{
    private final int n;
    private final Semaphore zeroSem = new Semaphore(1);  
    private final Semaphore oddSem = new Semaphore(0);
    private final Semaphore evenSem = new Semaphore(0);


    public ZeroEvenOdd(int n) 
    {
        this.n = n;
    }

    // printNumber.accept(x) outputs "x", where x is an integer.
    public void zero(IntConsumer printNumber) throws InterruptedException {
        for (int i = 1; i <= n; i++) {
            zeroSem.acquire();
            printNumber.accept(0);
            if (i % 2 == 1) {
                oddSem.release();
            } else {
                evenSem.release();
            }
        }
    }

    public void even(IntConsumer printNumber) throws InterruptedException {
        for (int i = 2; i <= n; i += 2) {
            evenSem.acquire();
            printNumber.accept(i);
            zeroSem.release();
        }
    }

    public void odd(IntConsumer printNumber) throws InterruptedException {
        for (int i = 1; i <= n; i += 2) {
            oddSem.acquire();
            printNumber.accept(i);
            zeroSem.release();
        }
    }
}

/// Fizz Buzz Multithreaded 
class FizzBuzz {
     private final int n; 

    // Semaphore to allow only the correct thread to print numbers
    private final Semaphore numberSemaphore; 

    // Semaphore to allow the "Fizz" thread to print
    private final Semaphore fizzSemaphore; 

    // Semaphore to allow the "Buzz" thread to print
    private final Semaphore buzzSemaphore; 

    // Semaphore to allow the "FizzBuzz" thread to print
    private final Semaphore fizzBuzzSemaphore; 

    // Constructor to initialize semaphores and set the limit
    public FizzBuzz(int n) { 
        this.n = n; 

        // Initially allow printing of numbers
        numberSemaphore = new Semaphore(1); 

        // Block "Fizz", "Buzz", and "FizzBuzz" threads initially
        fizzSemaphore = new Semaphore(0); 
        buzzSemaphore = new Semaphore(0); 
        fizzBuzzSemaphore = new Semaphore(0); 
    } 

     // Method to print "Fizz" if the number is divisible by 3 but not by 5
    public void fizz(Runnable printFizz) throws InterruptedException { 
        for(int i = 1; i <= n; i++) { 
            if(i % 3 == 0 && i % 5 != 0) { 
                // Wait for permission to print "Fizz"
                fizzSemaphore.acquire(); 

                // Execute the provided function to print "Fizz"
                printFizz.run(); 

              // Signal the next thread to proceed
                numberSemaphore.release(); 
            } 
        } 
    } 

    // Method to print "Buzz" if the number is divisible by 5 but not by 3
    public void buzz(Runnable printBuzz) throws InterruptedException { 
        for(int i = 1; i <= n; i++) { 
            if(i % 3 != 0 && i % 5 == 0) { 
                // Wait for permission to print "Buzz"
                buzzSemaphore.acquire(); 

                // Execute the provided function to print "Buzz"
                printBuzz.run(); 

                // Signal the next thread to proceed
                numberSemaphore.release(); 
            } 
        }
    }
        

     // Method to print "FizzBuzz" if the number is divisible by both 3 and 5
    public void fizzbuzz(Runnable printFizzBuzz) throws InterruptedException { 
        for(int i = 1; i <= n; i++) { 
            if(i % 3 == 0 && i % 5 == 0) { 
                // Wait for permission to print "FizzBuzz"
                fizzBuzzSemaphore.acquire(); 

                // Execute the provided function to print "FizzBuzz"
                printFizzBuzz.run(); 

                // Signal the next thread to proceed
                numberSemaphore.release(); 
            } 
        } 
    } 

    // printNumber.accept(x) outputs "x", where x is an integer.
    public void number(IntConsumer printNumber) throws InterruptedException { 
        for(int i = 1; i <= n; i++) { 
            // Wait for permission to print a number
            numberSemaphore.acquire(); 

            // Check divisibility and signal the appropriate thread
            if(i % 3 == 0 && i % 5 == 0) { 
                fizzBuzzSemaphore.release(); 
            } else if(i % 3 == 0) { 
                fizzSemaphore.release(); 
            } else if(i % 5 == 0) { 
                buzzSemaphore.release(); 
            } else { 
                // Execute the provided function to print the number
                printNumber.accept(i); 
                // Allow the next thread to proceed
                numberSemaphore.release(); 
            } 
        } 
    } 
}

/// Building HHO
class H2O {

    // Each water molecule needs 2 H and 1 O
    private final Semaphore hydrogenSemaphore;
    private final Semaphore oxygenSemaphore;

    public H2O() {
        // Allow 2 hydrogens per molecule
        hydrogenSemaphore = new Semaphore(2);

        // Allow 1 oxygen per molecule
        oxygenSemaphore = new Semaphore(0);
    }

    public void hydrogen(Runnable releaseHydrogen) throws InterruptedException {
        // Acquire a hydrogen permit
        hydrogenSemaphore.acquire();

        // Print "H"
        releaseHydrogen.run();

        // If both hydrogens are printed, allow oxygen
        if (hydrogenSemaphore.availablePermits() == 0) {
            oxygenSemaphore.release();
        }
    }

    public void oxygen(Runnable releaseOxygen) throws InterruptedException {
        // Wait until 2 hydrogens are printed
        oxygenSemaphore.acquire();

        // Print "O"
        releaseOxygen.run();

        // Reset for next molecule (release 2 hydrogen permits)
        hydrogenSemaphore.release(2);
    }
}

/// Design Bounded Blocking Queue
class BoundedBlockingQueue {

    // Semaphore to track the number of items in the queue (full spots)
    private final Semaphore full; 

    // Semaphore to track the number of available empty spots in the queue
    private final Semaphore empty; 

    // A concurrent deque to store the elements of the queue
    private final ConcurrentLinkedDeque<Integer> deque; 

    public BoundedBlockingQueue(int capacity) {
        // 'full' starts with 0 since the queue is empty initially
        full = new Semaphore(0); 
        // 'empty' starts with the capacity of the queue
        empty = new Semaphore(capacity); 
        // Initialize the concurrent deque to hold queue elements
        deque = new ConcurrentLinkedDeque<>(); 
    }

    // Method to get the current size of the queue
    public int size() throws InterruptedException { 
        int result = 0; 
        // Retrieve and return the size of the deque
        result = deque.size();
        return result; 
    } 

    // Method to add an element to the queue
    public void enqueue(int element) throws InterruptedException { 
        // Acquire an empty spot before adding an element
        empty.acquire(); 
        // Add the element to the front of the deque
        deque.addFirst(element); 
        // Release a full spot after adding the element
        full.release(); 
    } 

     // Method to remove and retrieve an element from the queue
    public int dequeue() throws InterruptedException { 
        int result = -1; 
        // Acquire a full spot before removing an element
        full.acquire(); 
        // Remove the element from the end of the deque
        result = deque.pollLast(); 
        // Release an empty spot after removing the element
        empty.release(); 
        return result; 
    } 
}

/// The Dining Philosophers
class DiningPhilosophers
{
    private final Lock forks[] = new Lock[5];
    private final Semaphore semaphore = new Semaphore(4);
    
    public DiningPhilosophers()
    {
        for (int i = 0; i < 5; i++)
            forks[i] = new ReentrantLock();
    }
    
    void pickFork(int id, Runnable pick)
    {
        forks[id].lock();
        pick.run();
    }
    
    void putFork(int id, Runnable put)
    {
        put.run();
        forks[id].unlock();
    }
    
    // call the run() method of any runnable to execute its code
    public void wantsToEat(int philosopher,
                           Runnable pickLeftFork,
                           Runnable pickRightFork,
                           Runnable eat,
                           Runnable putLeftFork,
                           Runnable putRightFork) throws InterruptedException
    {
        int leftFork = philosopher;
        int rightFork = (philosopher + 4) % 5;
        
        semaphore.acquire();
        
        pickFork(leftFork, pickLeftFork);
        pickFork(rightFork, pickRightFork);
        eat.run();
        putFork(rightFork, putRightFork);
        putFork(leftFork, putLeftFork);
        
        semaphore.release();
    }
}

/// Web Crawler Multithreaded
class WebCrawler 
{
  // Store the hostname from startUrl to filter URLs
  private String hostName;

  // Thread-safe map to store visited URLs and avoid duplicates
  private final ConcurrentHashMap<String, Boolean> urlHashMap = new ConcurrentHashMap<>();

  // Thread pool to process URLs concurrently
  private final ExecutorService executor = Executors.newFixedThreadPool(5);

  // Counter to track URLs to be processed
  private final AtomicInteger numOfUrlsToParse = new AtomicInteger(0);

  // Reference to the HtmlParser
  private HtmlParser htmlParser;

   // Worker Task that processes URLs in separate threads
  class Task implements Runnable 
  {
    private final String url;

    Task(String url) 
    {
      this.url = url;
    }

    @Override
    public void run() 
    {
      // Get all URLs from the current page
      for (String extractedUrl : htmlParser.getUrls(url)) 
      {
        // Extract hostname from URL
        String curHostName = extractedUrl.split("/")[2];
        // Check if URL has same hostname and hasn't been visited
        if (curHostName.equals(hostName) && urlHashMap.putIfAbsent(extractedUrl, true) == null) {
          // Increment counter for active tasks
          numOfUrlsToParse.addAndGet(1);
          // Submit new task to process this URL
          executor.submit(new Task(extractedUrl));
        }
      }
      // Decrement counter when task is complete
      numOfUrlsToParse.addAndGet(-1);
    }
  }

  // startUrl = "http://news.yahoo.com/news/topics/"
  public List crawl(String startUrl, HtmlParser htmlParser) 
  {
    // Extract hostname from startUrl
    // startUrl Split Array = ["http:", "", "news.yahoo.com", "news", "topics", ""]
    // hostname = "news.yahoo.com"
    hostName = startUrl.split("/")[2];
    this.htmlParser = htmlParser;

    // Mark startUrl as visited
    urlHashMap.put(startUrl, true);

    // Initialize counter and submit first task
    numOfUrlsToParse.incrementAndGet();
    executor.submit(new Task(startUrl));

    // Wait until all URLs have been processed
    while (numOfUrlsToParse.get() > 0) {
      try {
        // Sleep to avoid busy waiting
        Thread.sleep(80);
      } catch (Exception e) {
        // Handle exceptions
      }
    }

    // Shutdown the thread pool
    executor.shutdown();

    // Return all discovered URLs
    return new ArrayList<>(urlHashMap.keySet());
  }
}


