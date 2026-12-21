SELECT
    g.id,
    g.title,
    g.release_year,
    p.name AS platform_name,
    c.name AS company_name
FROM games g
JOIN genres ge ON ge.id = g.genre_id
JOIN platforms p ON p.id = g.platform_id
JOIN companies c ON c.id = g.company_id
WHERE ge.name = $1
ORDER BY g.release_year DESC, g.title;
