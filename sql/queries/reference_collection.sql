SELECT
    col.id,
    g.title,
    col.progress,
    col.score
FROM collection col
JOIN games g ON g.id = col.game_id
ORDER BY col.id;
