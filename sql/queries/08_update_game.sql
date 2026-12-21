UPDATE games
SET title = $2,
    release_year = $3,
    company_id = $4,
    platform_id = $5,
    genre_id = $6
WHERE id = $1
RETURNING id, title, release_year;
