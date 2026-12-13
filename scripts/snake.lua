-- All game rules are independent of SDL and the operating system.
W, H = 16, 12
function reset()
    body = {{x=5,y=5},{x=4,y=5},{x=3,y=5}}
    dx, dy, score, status = 1, 0, 0, 0
    spawn_food()
end
function occupied(x,y,limit)
    for i=1,limit or #body do
        if body[i].x==x and body[i].y==y then return true end
    end
    return false
end
function spawn_food()
    local free = {}
    for y=0,H-1 do
        for x=0,W-1 do
            if not occupied(x,y) then free[#free+1]={x=x,y=y} end
        end
    end
    if #free==0 then status=2; food=nil
    else food=free[math.random(#free)] end
end
function step(key)
    if key=='r' then reset(); return end
    if status~=0 then return end
    local directions={up={0,-1},down={0,1},left={-1,0},right={1,0}}
    local d=directions[key]
    if d and not (d[1]==-dx and d[2]==-dy) then dx,dy=d[1],d[2] end
    local x,y=body[1].x+dx,body[1].y+dy
    local eat=x==food.x and y==food.y
    if x<0 or x>=W or y<0 or y>=H or occupied(x,y,#body-(eat and 0 or 1)) then
        status=1; return
    end
    table.insert(body,1,{x=x,y=y})
    if eat then score=score+1; spawn_food() else table.remove(body) end
end
function cell(x,y)
    if body[1].x==x and body[1].y==y then return 2 end
    if occupied(x,y) then return 1 end
    if food and food.x==x and food.y==y then return 3 end
    return 0
end
reset()
