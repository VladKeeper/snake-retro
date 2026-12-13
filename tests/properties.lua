dofile('scripts/snake.lua')
math.randomseed(42)
local keys={'up','down','left','right',''}
for trial=1,500 do
    reset()
    for i=1,100 do
        local x,y,n,s=body[1].x,body[1].y,#body,score
        step(keys[math.random(#keys)])
        if status==1 then break end
        assert(math.abs(body[1].x-x)+math.abs(body[1].y-y)==1)
        assert(#body==n or #body==n+1)
        assert(score-s==#body-n and #body==score+3)
        local seen={}
        for _,p in ipairs(body) do
            assert(p.x>=0 and p.x<W and p.y>=0 and p.y<H)
            local k=p.y*W+p.x; assert(not seen[k]); seen[k]=true
        end
        if status==2 then assert(#body==W*H); break end
        assert(not occupied(food.x,food.y))
    end
end
print('500 randomized property trials passed')
