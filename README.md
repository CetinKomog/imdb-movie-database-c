# C-Movie-Data-Parser 🎬

This is a command-line program I wrote in C to read, parse, and manage a movie dataset. I built this to practice memory management and data parsing in C.

## What does it do?
It basically reads a dataset (`movie.txt`) containing various movie details (like budget, release year, genres, directors, and IMDb scores) and loads them into struct arrays. 

From the command-line menu, you can:
* List all movies.
* Filter movies by a specific release year or a minimum IMDb score.
* Search for a specific movie title to see its full details.
* See the frequency of all movie genres in the dataset.

## Technical Stuff
* **Language:** C
* **Focus:** I focused heavily on dynamic memory allocation (`malloc`, `realloc`) and making sure there are absolutely no memory leaks (`free`ing everything properly at the end).
* **Parsing:** Used `strtok` and custom logic to parse strings and handle nested data (like multiple genres or directors for a single movie).

## How to use it
Just compile the `main.c` file and run it. Make sure the `movie.txt` file is in the same folder.

```bash
gcc main.c -o movie_db
movie_db.exe
