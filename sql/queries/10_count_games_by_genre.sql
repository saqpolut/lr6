SELECT
    ge.name AS genre_name,
    COUNT(g.id) AS games_count
FROM genres ge
LEFT JOIN games g ON g.genre_id = ge.id
GROUP BY ge.name
ORDER BY games_count DESC, ge.name;
