#include <div0/db/memory_database.h>
#include <div0/evm/evm.h>
#include <div0/evm/forks.h>
#include <div0/state/memory_account_provider.h>
#include <div0/state/memory_code_provider.h>
#include <div0/state/memory_storage_provider.h>
#include <div0/state/state_context.h>

int main() {
  // 1. Create in-memory database and state providers
  div0::db::MemoryDatabase database;
  div0::state::MemoryStorageProvider storage(database);
  div0::state::MemoryAccountProvider accounts;
  div0::state::MemoryCodeProvider code;

  // 2. Create state context
  div0::state::StateContext state_ctx(storage, accounts, code);

  // 3. Create EVM instance
  div0::evm::EVM evm(state_ctx, div0::evm::Fork::Shanghai);

  // 4. Hardcoded bytecode: PUSH1 1, PUSH1 2, ADD, STOP
  // This computes 1 + 2 = 3
  static constexpr uint8_t bytecode[] = {
      0x60, 0x01,  // PUSH1 1
      0x60, 0x02,  // PUSH1 2
      0x01,        // ADD
      0x00         // STOP
  };

  // 5. Create block context
  div0::evm::BlockContext block_ctx{
      .number = 1,
      .timestamp = 1700000000,
      .gas_limit = 30000000,
      .chain_id = 1,
      .get_block_hash = [](uint64_t) { return div0::types::Uint256{}; }};

  // 6. Create execution environment
  div0::evm::ExecutionEnvironment env{
      .block = &block_ctx,
      .tx = {.origin = div0::types::Address{}, .gas_price = div0::types::Uint256{}},
      .call = {.value = div0::types::Uint256{},
               .gas = 100000,
               .code = std::span(bytecode),
               .input = {},
               .caller = div0::types::Address{},
               .address = div0::types::Address{},
               .is_static = false}};

  // 7. Execute
  auto result = evm.execute(env);

  // 8. Return success/failure
  return result.status == div0::evm::ExecutionStatus::Success ? 0 : 1;
}
