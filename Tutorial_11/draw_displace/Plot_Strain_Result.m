% 1. 讀 mesh 與 Fixed_x
load('AllResults.mat', 'x', 'y', 'ele', 'Fixed_x');

% 2. 讀自由節點的 x, y 位移
raw_disp = load('result_x.txt');  % nFreeNode×2
disp = reshape(raw_disp, 2, [])';
u_x_free = disp(:,1);   % X方向位移
u_y_free = disp(:,2);   % Y方向位移

% 3. 補到全域 mesh（固定點補0）
u_x_full = zeros(size(x));
u_y_full = zeros(size(x));
u_x_full(Fixed_x==0) = u_x_free;
u_y_full(Fixed_x==0) = u_y_free;

% 4. 變形後的新節點座標
SCALE = 10; % 形變放大倍率
x_def = x + SCALE * u_x_full;
y_def = y + SCALE * u_y_full;

% 5. 疊加圖
figure; hold on;

% 畫未變形 mesh（藍色細線）
trimesh(ele, x, y, zeros(size(x)), 'EdgeColor', [0.2 0.3 1], 'LineWidth', 0.3);

% 畫變形後 mesh（紅色細線）
trimesh(ele, x_def, y_def, zeros(size(x)), 'EdgeColor', [1 0.1 0.1], 'LineWidth', 0.3);

title('Overlay of Undeformed and Deformed Mesh (Scale = 10)');
xlabel('x [m]'); ylabel('y [m]');
view(2); axis equal tight;
legend({'Undeformed Mesh','Deformed Mesh (scaled x10)'}, 'Location', 'northwest');
set(gca,'xtick',[],'ytick',[])


