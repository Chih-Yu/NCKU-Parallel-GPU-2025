function [OUTPUT] = Disk_Brake()
    % Prof. Matthew Smith, ME, NCKU

    % Specify constants
    NU = 0.3;  % Poisson's ratio
    E = 210e9; % Modulus of Elasticity
    t = 0.002; % Thickness of plate, 2mm 

    % Load the mesh file, line by line
    S = readlines('Brake_Mesh_Export.mphtxt');
    % Now, we need to build the x, y and z bit by bit
    No_nodes = 13964; % This is from the file
    nodes_start = 3;  % This is the line from the file where the node listings start
    figure
    hold on
    for i = 1:1:No_nodes
        [xr] = sscanf(S(nodes_start+i),'%f\n');
        x(i,1) = xr(1);
        y(i,1) = xr(2);
        z(i,1) = 0.0;

        % Check the location - if they are less than 20mm from the center,
        % these are fixed
        radius = sqrt(x(i,1).^2 + y(i,1).^2);
        if (radius < 21)
            Fixed_x(i,1) = 1;
            Fixed_y(i,1) = 1;
        else
            Fixed_x(i,1) = 0;
            Fixed_y(i,1) = 0;
        end

        % Now come up with some forces
        radius = sqrt((x(i,1)-45).^2 + (y(i,1)-65).^2);
        if (radius < 5)
            F_x(i,1) = 500;
            F_y(i,1) = -500;
        else
            F_x(i,1) = 0;
            F_y(i,1) = 0;
        end

    end

    % These are nice to uncomment for debugging
    %plot(x(Fixed_x==0),y(Fixed_x==0),'b.')
    %hold on
    %plot(x(Fixed_x==1),y(Fixed_x==1),'r.')
    % Draw the nodes where there is a force
    %plot(x(F_x>0),y(F_x>0),'yo')

    % This x is in mm, change it to m
    x = x/1000;
    y = y/1000;
    z = z/1000;

    % Now to define the elements
    no_ele = 25946
    tri_start = 13968
    for i = 1:1:no_ele
        [xr]=sscanf(S(tri_start+i), '%f\n');
        xr = xr + 1;
        ele(i,:) = xr';
    end

    % Create K
    % The stiffness matrix is No_nodes*2 x No_nodes*2 in size
    % because each mode has 2 dof (x and y displacement)
    K = zeros(No_nodes*2,No_nodes*2);

    for i = 1:1:no_ele
        k = Calc_Local_K(E,NU,t,x(ele(i,1)),y(ele(i,1)),x(ele(i,2)), ...
                        y(ele(i,2)), x(ele(i,3)),y(ele(i,3)));
        K = Calc_Global_K(K,k,ele(i,1), ele(i,2), ele(i,3));
    end

    % Partition the global K matrix to account for nodes
    % which are fixed in their respective directions.
    %[Kr, Fr] = Partition_K_F(K, F_x, F_y, Fixed_x, Fixed_y);

    % Solve the partitioned system for displacements
    % This solves the system Kr.u = Fr
    % Since Kr is symmetric, we could use CG to solve for u.
    % Instead, we are using a proper matrix inverse here.
    %u = Kr\Fr;
    u = readmatrix("result_x.txt");
    % Compute the Reaction Forces
    % First compute the global displacement vector
    % This is more of an "un-partition", actually...
    [U] = Partition_U(u, Fixed_x, Fixed_y);
    % Calculate the global nodal force vector
    F = K*U;

    % Calculate the element stress vector
    for i = 1:1:no_ele
        % Compute the U vector (6x1) for this element
        U_local = [U(2*(ele(i,1)-1)+1); U(2*(ele(i,1)-1)+2); ...
                U(2*(ele(i,2)-1)+1); U(2*(ele(i,2)-1)+2); ...
                U(2*(ele(i,3)-1)+1); U(2*(ele(i,3)-1)+2)];
        S = Calc_Stress(E, NU, x(ele(i,1)),y(ele(i,1)),...
                                        x(ele(i,2)),y(ele(i,2)), ...
                                        x(ele(i,3)),y(ele(i,3)), ...
                                        1, U_local);
        % Record this global
        Sr(i,:) = S';
    end

    % Draw the result
    trimesh(ele, x, y, z);
    index = 1;
    SCALE = 10;
    for i = 1:1:length(x)
        x_new(i) = x(i) + SCALE*U(index);
        index = index + 1;
        y_new(i) = y(i) + SCALE*U(index);
        index = index + 1;
    end
    hold on
    trimesh(ele, x_new, y_new, z+1.0);
    view(2);
    
    save("AllResults.mat", '-v7.3')
    
% === Post-processing: Visualize von Mises stress with trisurf ===
    PlotVonMisesStress(ele, x, y, z, Sr, U);


end

