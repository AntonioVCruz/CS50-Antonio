--write a SQL query to list the titles of all movies in which both Bradley Cooper and Jennifer Lawrence starred.
SELECT DISTINCT title FROM movies JOIN stars ON movies.id = stars.movie_id
WHERE movies.id IN (SELECT id FROM movies WHERE id IN (SELECT movie_id FROM stars WHERE person_id IN ( SELECT id FROM people WHERE name = 'Jennifer Lawrence')))
AND movies.id IN (SELECT id FROM movies WHERE id IN (SELECT movie_id FROM stars WHERE person_id IN ( SELECT id FROM people WHERE name = 'Bradley Cooper')));
