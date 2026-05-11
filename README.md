_This proyect has been created as part of the 42 curriculum by elangari._

# 📜🧵 Philosophers 🧵📜

## 🌟 **Description**
This proyect is a simulation of the philosophers problem using computer threads and, doing that, aid on the understanding of the [pthread library](https://pubs.opengroup.org/onlinepubs/7908799/xsh/pthread.h.html) and of concepts like concurrency and parallelism. It's written in C (and Makefile).
### The philosophers problem
The philosophers problem is a scenario commonly used in computer science to represent concurrency and the management of threads.
It presents **n** philosophers (at least one) sitting at a round table with a plate of spaghetti in the middle.  
Each philosopher has a number ranging from 1 to _number\_of\_philosophers_. Philosopher number 1 sits next to philosopher number _number\_of\_philosophers_. Any other philosopher, numbered **n**, sits between philosopher **n** - 1 and philosopher **n** + 1.  
There are also forks in the table, one for each philosopher, and each one is placed in between them as it's shown in the picture bellow.   
![Philosophers table](img/an_illustration_of_the_dining_philosophers_problem.png)  
_(Having one plate of pasta in the middle, as the subject declares, or multiple, as in this image, does not change the simulation, and prefer best this way of visualizing it but, if you don't like it, feel free to look for other images or use your imagination ^^)._  

The philosophers take turns eating, thinking, and sleeping. While they are eating, they are not thinking nor sleeping; while thinking, they are not eating nor sleeping; and, of course, while sleeping, they are not eating nor thinking.  
To eat they must have both the fork on their right and their left, they cannot pick any other fork.  
When a philosopher has finished eating, they put their forks back on the table and start sleeping. Once awake, they start thinking again. The simulation stops when a philosopher dies of starvation.  
Philosophers do not communicate with each other nor know if one of them is about to die.
And, lastly, **philosophers should avoid dying!**

### Important concepts
* **Concurrency vs Parallelism:**  
	Both concurrency and parallelism are about managing multiple task at once. The difference is that in concurrency, the computer switches between them very fast so it _looks_ as if they are happening at the same time but the cpu is actually jumping from one to another. Parallelism is about executing the tasks simultaneusly, using multiple cores.   
	![Concurrency and parallelism comparation](img/concurrency_vs_parallelism.jpeg)

* **Threads:**  
	Independent unit of execution within a process. They can execute code instructions independently from and in parallel to other threads. Each philosopher is represented by a thread following a routine while an extra thread monitors them in case one dies.

* **Mutexes:**  
	Used to temporarily block specific code sections so that only one thread can access it at a time.
	One of the uses of mutexes in this simulation is to block each fork so only the philosophers using it is able to access it. 

* **Deadlock:**  
	Scenario where a group of processes (or threads) are blocked because each one is waiting for a resource held by another. In this project that would happen if each philosopher took a fork and waited for the other one to be available forever.
	This is solved by making even philosophers go for the right fork first while odd ones go for the left one. That makes so they are never waiting for a fork that will never be available.

* **Data Races:**  
	Occurs in multitheading when more than one thread access the same memmory location at the same time and at least one of them rewrites that memmory.  
	In this simulation it can happen when two philosophers try to take the same fork to eat. This is avoided by using mutexes to block each fork while being used.

* **Race Conditions:**  
	Bug where the outcome of a situation depends on the timing or the order of uncontrollable events, like threads or processes. This, like data races, happens when two philosophers try to acces the same fork simultaneoulsy, and is also prevented by the use of mutexes.

## 🚀 **Instructions**
<!-- ### Installation -->
### Compilation
To compile this program just run `make` on the root directory of this repo. It is set to compile with _clang_ and the flags `-Wall -Wextra -Werror` as it is mandated by 42's norm. Each file binary will be created on the **obj** directory with the exception of the final program binary, which will be created on the root directory. If the **obj** directory does not exist it will be automatically created.

* Other compilation options include:
	* `make debug` -> Compiles with the additional flags `-g3 -fsanitize=address`. Can be used with debbugging and/or compilation purposes.
	* `make clean` -> Deletes the objects (everything on the **obj** directory, including the directory itself).
	* `make fclean` -> Does the same thing `make clean` does and deletes the _philo_ binary.
	* `make re` -> Does the same thing `make fclean` does and recompiles with `make`.

### Usage
This program needs a minimum of 4 parameters to be executed and a maximum of 5, those being:

1.	**_number\_of\_philosophers_**: The number of philosophers and also the number of forks.

2.	**_time\_to\_die_** (in milliseconds): If a philosopher has not started eating within _time\_to\_die_ milliseconds since the start of their last meal or the start of the simulation, they die.

3.	**_time\_to\_eat_** (in milliseconds): The time it takes for a philosopher to eat. During that time, they will need to hold two forks.

4.	**_time\_to\_sleep_**  (in milliseconds): The time a philosopher will spend sleeping.

5.	**_number\_of\_times\_each\_philosopher\_must\_eat_** (optional argument): If all philosophers have eaten at least _number\_of\_times\_each\_philosopher\_must\_eat_
times, the simulation stops. If not specified, the simulation stops when a philosopher dies.

The program will only accept paremeters set between 1 and _INT\_MAX_.

## 📚 **Resources**
* To start the project and to understand threads and the pthread library:
	* [Unix threads in C by _CodeVault_](https://www.youtube.com/playlist?list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2)
	<!-- * [Are "data races" and "race condition" actually the same thing in context of concurrent programming](https://stackoverflow.com/questions/11276259/are-data-races-and-race-condition-actually-the-same-thing-in-context-of-conc) -->

* Manual Pages:
	* [OpenGroup](https://pubs.opengroup.org)
	* [Linux Manual Page](https://man7.org)

* To write this README:
	* [Interactive Markdown Lessons](https://www.markdowntutorial.com/)
	* [A Complete Markdown Tutorial](https://dev.to/mahbubumithu/a-complete-markdown-tutorial-from-basics-to-advanced-41nb)  
	* [How to write a good README](https://github.com/banesullivan/README)
