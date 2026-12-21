SELECT
    g.id,
    g.title,
    g.release_year,
    ge.name AS genre_name,
    c.name AS company_name
FROM games g
JOIN platforms p ON p.id = g.platform_id
JOIN genres ge ON ge.id = g.genre_id
JOIN companies c ON c.id = g.company_id
WHERE p.name = $1
ORDER BY g.title;
