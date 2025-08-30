# ATM Management System

A comprehensive command-line ATM management system built in C, providing secure banking operations with user authentication and account management features.

## Features

### Authentication
- **User Registration** - Create new user accounts with unique usernames
- **User Login** - Secure login with hidden password input
- **Password Protection** - Masked password entry for security

### Account Management
- **Create New Accounts** - Support for multiple account types
- **View All Accounts** - List all accounts owned by the user
- **Account Details** - Detailed view with interest calculations
- **Update Account Info** - Modify country and phone number
- **Remove Accounts** - Secure account deletion with confirmation
- **Transfer Ownership** - Transfer accounts between users

### Banking Operations
- **Make Transactions** - Deposit and withdraw funds
- **Interest Calculations** - Automatic interest computation based on account type
- **Balance Management** - Real-time balance updates
- **Transaction Restrictions** - Fixed accounts prevent transactions

### Account Types Supported
- **Savings** - 7% annual interest, paid monthly
- **Current** - No interest, full transaction access
- **Fixed01** - 4% annual interest, 1-year term, no transactions
- **Fixed02** - 5% annual interest, 2-year term, no transactions  
- **Fixed03** - 8% annual interest, 3-year term, no transactions

## Project Structure

```
.
├── data/
│   ├── users.txt          # User credentials storage
│   └── records.txt        # Account records storage
├── src/
│   ├── header.h           # Function declarations and structures
│   ├── main.c             # Main program and menu system
│   ├── auth.c             # Authentication functions
│   └── system.c           # Core banking operations
├── Makefile               # Build configuration
└── README.md              # This file
```

## Quick Start

### Prerequisites
- GCC compiler
- Unix/Linux environment (for terminal features)
- Make utility

### Installation

1. **Clone or download the project**
   ```bash
   # If using git
   git clone https://github.com/moseeh/atm-management-system
   cd atm-management-system
   ```

2. **Build the project**
   ```bash
   make all
   ```

3. **Run the application**
   ```bash
   ./atm
   ```

### Build Commands

```bash
# Build the project
make all

# Build without data directory creation
make

# Clean object files
make clean

# Clean everything (including data files)
make cleanall
```

## Data Storage Format

### Users File (`data/users.txt`)
```
user_id username password
0 Alice 1234password
1 Michel password1234
```

### Records File (`data/records.txt`)
```
record_id user_id username account_number date country phone balance account_type
0 0 Alice 0 10/02/2020 germany 986134231 11090830.00 current
1 1 Michel 2 10/10/2021 portugal 914134431 1920.42 savings
```

## Usage Guide

### First Time Setup
1. Run the application: `./atm`
2. Choose option `[2] - register`
3. Enter a unique username (3+ characters)
4. Enter a secure password (4+ characters)
5. Confirm your password
6. Login with your new credentials

### Creating Your First Account
1. From the main menu, select `[1] - Create a new account`
2. Enter today's date (mm/dd/yyyy format)
3. Choose a unique account number
4. Provide your country and phone number
5. Enter initial deposit amount
6. Select account type from available options

### Making Transactions
1. Select `[5] - Make Transaction`
2. Enter the account ID
3. Choose transaction type (deposit/withdraw)
4. Enter transaction amount
5. Confirm the operation

**Note**: Fixed accounts (fixed01, fixed02, fixed03) do not allow transactions.

### Interest Calculations
The system automatically calculates interest based on account type:

- **Savings**: 7% annual, paid monthly on deposit day
- **Fixed01**: 4% annual, paid after 1 year
- **Fixed02**: 5% annual, paid after 2 years  
- **Fixed03**: 8% annual, paid after 3 years
- **Current**: No interest

##  Security Features

- **Password Masking** - Passwords are hidden during input
- **Input Validation** - Comprehensive validation prevents crashes
- **Safe Input Handling** - Prevents buffer overflow attacks
- **Account Ownership** - Users can only access their own accounts
- **Confirmation Prompts** - Critical operations require confirmation

## Technical Features

### Robust Input Handling
- **Type-Safe Input** - Prevents crashes from invalid input types
- **Buffer Overflow Protection** - Safe string handling throughout
- **Date Validation** - Ensures valid dates for account creation
- **Numeric Validation** - Proper handling of monetary values

### Error Handling
- **File Operation Safety** - Graceful handling of file errors
- **Memory Management** - Proper memory allocation and cleanup
- **Recovery Mechanisms** - User-friendly error recovery options

### Code Organization
- **Modular Design** - Separated authentication, core logic, and UI
- **Clean Architecture** - Clear separation of concerns
- **Maintainable Code** - Well-structured and documented

## File Descriptions

### `src/main.c`
- Main program entry point
- Menu system implementation
- Safe input handling functions
- Program flow control

### `src/auth.c`
- User registration and login
- Password management
- User authentication functions
- User ID management

### `src/system.c`
- Core banking operations
- Account management functions
- Transaction processing
- File I/O operations

### `src/header.h`
- Structure definitions
- Function declarations
- System includes


## License

This project is created for educational purposes. Feel free to use, modify, and distribute as needed for learning and development.

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test thoroughly
5. Submit a pull request

---

**Happy Banking!**