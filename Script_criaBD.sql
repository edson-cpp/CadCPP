-- Table: customers
CREATE TABLE customers (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT,
    street TEXT,
    numb TEXT,
    zipcode TEXT,
    state TEXT,
    city TEXT,
    district TEXT,
    phone TEXT,
    ssn TEXT, --Social Security Number
    email TEXT
);

-- Table: accounts
CREATE TABLE accounts (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    description TEXT NOT NULL,
    agency TEXT NOT NULL,
    numb TEXT NOT NULL
);

-- Table: products
CREATE TABLE products (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    description TEXT NOT NULL,
    unity TEXT,
    price NUMERIC(10, 2)
);

-- Table: sales
CREATE TABLE sales (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    id_customers INTEGER,
    customer_name TEXT,
    date_sale TEXT,
    total_sale NUMERIC(10, 2),
    FOREIGN KEY (id_customers) REFERENCES customers (id)
);

-- Table: saleproducts
CREATE TABLE saleproducts (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    id_sales INTEGER,
    id_products INTEGER,
    product_description TEXT,
    price NUMERIC(10, 2),
    qtty NUMERIC(10, 2),
    total_item NUMERIC(10, 2),
    FOREIGN KEY (id_sales) REFERENCES sales (id),
    FOREIGN KEY (id_products) REFERENCES products (id)
);

