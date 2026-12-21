SELECT
    g.id,
    g.title,
    g.release_year,
    c.name AS company_name,
    p.name AS platform_name,
    ge.name AS genre_name
FROM games g
JOIN companies c ON c.id = g.company_id
JOIN platforms p ON p.id = g.platform_id
JOIN genres ge ON ge.id = g.genre_id
WHERE g.title ILIKE '%' || $1 || '%'
ORDER BY g.title;
