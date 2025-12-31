function k = Calc_Local_K(E, NU, t, x1, y1, x2, y2, x3, y3)
    % Calculate the local stiffness matrix for a triangular element

    % Construct the area matrix
    A = [1, x1, y1;
         1, x2, y2;
         1, x3, y3];
    Area = 0.5 * det(A);

    % Shape function derivatives
    b1 = y2 - y3;
    b2 = y3 - y1;
    b3 = y1 - y2;
    c1 = x3 - x2;
    c2 = x1 - x3;
    c3 = x2 - x1;

    B = (1 / (2 * Area)) * [b1, 0, b2, 0, b3, 0;
                            0, c1, 0, c2, 0, c3;
                            c1, b1, c2, b2, c3, b3];

    % Material matrix (plane stress)
    D = (E / (1 - NU^2)) * [1, NU, 0;
                            NU, 1, 0;
                            0, 0, (1 - NU) / 2];

    % Local stiffness matrix
    k = t * Area * (B' * D * B);
end
