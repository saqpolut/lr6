SELECT
    g.id,
    g.title,
    g.release_year,
    p.name AS platform_name
FROM games g
JOIN platforms p ON p.id = g.platform_id
ORDER BY g.id;
