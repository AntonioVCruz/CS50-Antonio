-- write a SQL query to list the names of all people who have directed a movie that received a rating of at least 9.0.
SELECT name FROM people WHERE id IN (SELECT person_id FROM directors JOIN movies ON directors.movie_id = movies.id WHERE movies.id IN (SELECT movie_id FROM ratings WHERE rating >= 9.0));
