_This proyect has been created as part of the 42 curriculum by elangari._

# 📜🧵 Philosophers 🧵📜

## 🌟 **Description**
This proyect seeks to solve the philosophers problem using computer threads and, doing that, aid on the understanding of the [pthread library](https://pubs.opengroup.org/onlinepubs/7908799/xsh/pthread.h.html) and of concepts like concurrency and parallelism. It's written in C (and Makefile).
### The philosophers problem


### Important concepts
* **Concurrency:** 
* **Parallelism:**
* **Threads:**
* **Mutexes:**
* **Deadlock:**
* **Data Races:**
* **Race Conditions:**


### Allowed functions


## 🚀 **Instructions**
### Compilation
To compile this program just run `make` on the root directory of this repo. It is set to compile with clang and the flags `-Wall -Wextra -Werror` as it is mandated by 42's norm. Each file binary will be created on the **obj** directory with the exception of the final program binary, which will be created on the root directory. If the **obj** directory does not exist it will be automatically created.

* Other compilation otions include:
	* `make debug` -> Compiles with the additional flags `-g3 -fsanitize=address`. Can be used with debbugging and/or compilation purposes.
	* `make clean` -> Deletes the objects (everything on the **obj** directory, including the directory itself).
	* `make fclean` -> Does the same thing `make clean` does and deletes the _philo_ binary.
	* `make re` -> Does the same thing `make fclean` does and recompiles with `make`.

### Usage
This program needs a minimum of 4 parameters to be executed and a maximum of 5, those being:

1.	**_number\_of\_philosophers_**: The number of philosophers and also the number of forks.

2.	**_time\_to\_die_** (in milliseconds): If a philosopher has not started eating within time_to_die milliseconds since the start of their last meal or the start of the simulation, they die.

3.	**_time\_to\_eat_** (in milliseconds): The time it takes for a philosopher to eat. During that time, they will need to hold two forks.

4.	**_time\_to\_sleep_**  (in milliseconds): The time a philosopher will spend sleeping.

5.	**_number\_of\_times\_each\_philosopher\_must\_eat_** (optional argument): If all philosophers have eaten at least number_of_times_each_philosopher_must_eat
times, the simulation stops. If not specified, the simulation stops when aphilosopher dies.

The proramm will only accept paremeters set between 1 and _INT\_MAX_.

## 📚 **Resources**
* To start the project and to understand threads and the pthread library:
	* [Unix threads in C by _CodeVault_](https://www.youtube.com/playlist?list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2)

* Manual Pages:
	* [OpenGroup](https://pubs.opengroup.org)
	* [Linux Manual Page](https://man7.org)

* To write this README:
	* [Interactive Markdown Lessons](https://www.markdowntutorial.com/)
	* [A Complete Markdown Tutorial](https://dev.to/mahbubumithu/a-complete-markdown-tutorial-from-basics-to-advanced-41nb)  
	* [How to write a good README](https://github.com/banesullivan/README)
